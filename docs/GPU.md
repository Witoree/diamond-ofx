# GPU rendering in Diamond OFX v0.08

Diamond uses the Windows OpenCL driver automatically. It prefers a GPU with dedicated memory and uses the CPU when a job is too small, an input needs an unsupported layout or region, or the GPU cannot complete the job. There is no extra SDK to install.

## Which effects use the GPU?

| Effect or transition | Work performed on the GPU |
| --- | --- |
| `D_Shake`, `D_BlurMoCurves` | Sample and combine multiple shutter positions. Shake needs at least four samples and a source covering the logical frame exactly. The default Shake shutter is closed. |
| `D_BlurDirectional` | Sample along the exposure line, weight the samples and mix with the original. |
| `D_RackDefocus` | Boost highlights, reduce large apertures, calculate row sums, convolve the iris and reconstruct the output. The CPU calculates the iris outline. |
| `D_DissolveShake`, `D_SwishPan` | Transform and sample both clips for each shutter position and blend them. Exact transition endpoints bypass the motion kernel. |
| `D_Glare` | Sample three colored rings, upsample and composite. Highlight extraction, initial blur and recursive ray scattering still run on the CPU. |
| `D_Rays`, `D_EdgeRays` | Find highlights, detect contours for Edge Rays, accumulate rays and composite. |
| `D_Glow` | Extract highlights, apply the near and broad blur passes and composite. |
| `D_GlowAura`, `D_GlowDarks`, `D_GlowEdges`, `D_GlowNoise`, `D_UltraGlow`, `D_FilmEffect`, `D_DissolveGlow` | Accelerate the shared bloom stage when active. Effect-specific masks, grading and other layers can still use the CPU. |

The other 35 plug-ins use the CPU. The host provides frames in system memory. Diamond still uses the CPU for host communication, parameter evaluation and format conversions. Tightly packed premultiplied RGBA float input can be read directly. Other layouts, including negative row strides, go through the conversion path. Each GPU job has its own queue and working buffers. Its passes share those buffers until the final readback.

## Measured performance

Best of three renders per setting in the headless test host on Windows x64 with an NVIDIA GeForce RTX 5060 Ti, driver 621.01. These are milliseconds per frame at **3840 × 2160** with default controls and synthetic premultiplied float RGBA footage. Both builds used automatic device selection. The v0.07.2 reference was built from `b9f4d8b`. Timing covers the OpenFX render call including transfers. Clip decoding, preview display and export encoding are outside this benchmark.

| Effect | v0.07.2 | v0.08 | Speedup |
| --- | ---: | ---: | ---: |
| D_BlurDirectional | 537.8 | 101.2 | 5.31× |
| D_EdgeRays | 421.3 | 107.1 | 3.93× |
| D_DissolveShake | 494.9 | 147.3 | 3.36× |
| D_Glow | 363.3 | 114.9 | 3.16× |
| D_RackDefocus | 269.0 | 94.9 | 2.83× |
| D_SwishPan | 369.3 | 131.1 | 2.82× |
| D_Glare | 178.0 | 119.1 | 1.49× |

The first job includes OpenCL startup and kernel compilation. In a separate cold run the first 4K Glow render took 1.75 seconds. Timings vary with the editor, driver, clip, settings and other work on the machine. The results do not establish real-time 4K playback. VEGAS and Resolve checks are tracked on the [roadmap](ROADMAP.md).

## Verification

[Build the bundle and harness](BUILD.md), then run these commands from the repository root in Command Prompt.

```bat
set "FX=build\Diamond.ofx.bundle\Contents\Win64\Diamond.ofx"
set "TEST=build\tests\Harness.exe"
%TEST% %FX% --check-gpu --size 321x181
%TEST% %FX% --check-gpu --size 463x259 --depths float --tile --bottom-up
%TEST% %FX% --size 640x360
%TEST% %FX% --size 160x90 --depths float --layouts rgba-premult --cancel-after 3
set "TOP=D_Glow,D_RackDefocus,D_BlurDirectional,D_EdgeRays,D_Glare,D_DissolveShake,D_SwishPan"
%TEST% %FX% --only %TOP% --size 3840x2160 --depths float --layouts rgba-premult --repeat 3
%TEST% %FX% --only %TOP% --size 3840x2160 --depths float --layouts rgba-premult --check-gpu
```

`--check-gpu` needs a working GPU. It renders a CPU reference and requests OpenCL on the same input. A missing completed GPU job, a nonfinite value or an error outside tolerance fails the test. Straight RGB is premultiplied for comparison and alpha is checked separately. Maximum channel error is limited to 0.001 for float and 16-bit samples, or just over two levels for 8-bit samples. Mean absolute error must be at most 0.00005.

The RTX run passed 288 full-frame comparisons, 96 tiled comparisons with negative row strides and 14 comparisons at 4K. The worst absolute channel error in the 4K set was 0.00001193. The default suite completed 936 renders across all 52 plug-ins.

With GPU work disabled at 320 × 180, 927 of 936 renders matched v0.07.2 byte for byte. The nine changed hashes were the varied straight-alpha cases of Glare, Glint and Streaks across three bit depths. Pixel inspection found identical alpha and differences confined to RGB at zero or subnormal coverage. The old float output contained nonfinite values there.

## Troubleshooting

To isolate a driver problem, set `DIAMOND_GPU=off` in a Command Prompt and launch the host from that prompt. Close the host and clear the setting with `set "DIAMOND_GPU="` before relaunching normally. A host already running in another process will keep its old environment. For testing, `DIAMOND_GPU=force` bypasses size thresholds. Unsupported cases and driver failures can still fall back to CPU. Use the harness's completed job counter to confirm execution.
