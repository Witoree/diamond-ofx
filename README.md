# Diamond OFX

![Diamond OFX](docs/assets/diamond-banner.png)

Personal project. vibe coded this with AI because I wanted camera shake for my VEGAS edits and not spend 80 USD on a certain plugin.

**[Download v0.07.2](https://github.com/Witoree/diamond-ofx/releases/tag/v0.07.2)** for Windows x64. Close VEGAS and copy `Diamond.ofx.bundle` from the Win64 ZIP to `C:\Program Files\Common Files\OFX\Plugins\`. Reopen VEGAS and look under **Video FX → Diamond** or **Transitions → Diamond**. [All releases](https://github.com/Witoree/diamond-ofx/releases) · [Install guide](docs/INSTALL.md)

## What's in v0.08

Diamond can now use OpenCL for 17 effects and transitions. That includes motion-blurred camera shake, directional blur, rack defocus, glare, rays and the bloom used by eight effects and transitions. The 52 existing plug-in IDs and controls are unchanged.

Diamond prefers a dedicated GPU. Small jobs, unsupported inputs and systems without a working OpenCL driver use the CPU. The first frame may take longer while the driver compiles a kernel.

[GPU coverage and benchmarks](docs/GPU.md) · [Roadmap](docs/ROADMAP.md) · [Build from source](docs/BUILD.md)

## Effects

`D_Shake`, `D_LensFlare`, `D_Glow`, `D_BlurMoCurves`, `D_DigitalDamage`, `D_Rays`, `D_UltraZap`, `D_PixelSort`, `D_RackDefocus`, `D_LightLeak`, `D_FilmEffect`, `D_VHSDamage`, `D_FilmBurn`, `D_DistortRGB`, `D_WarpFishEye`, `D_WarpWaves`, `D_Glare`, `D_Glint`, `D_Streaks`, `D_HalfTone`, `D_BleachBypass`, `D_Blur`, `D_BlurDirectional`, `D_Sharpen`, `D_Vignette`, `D_Grain`, `D_Halation`, `D_GlowAura`, `D_GlowDarks`, `D_GlowDist`, `D_GlowEdges`, `D_GlowNoise`, `D_GlowOrthicon`, `D_GlowRainbow`, `D_GlowRings`, `D_UltraGlow`, `D_EdgeRays`, `D_GlintRainbow`, `D_BokehLights`, `D_DropShadow`, `D_Flashbulbs`, `D_Light3D`, `D_SpotLight`, `D_Hotspots`, `D_FilmDamage`, `D_GrainStatic`, `D_UltraGrain`, and `D_ImageInImage`.

Enable **Perspective** in `D_ImageInImage` to animate the four corner points. Preview handles appear in hosts that support OpenFX overlays. `D_Light3D` accepts a **Normals** clip in the OpenFX General context.

## Transitions

`D_Dissolve`, `D_DissolveGlow`, `D_DissolveShake`, and `D_SwishPan`.

[Changelog](CHANGELOG.md) · [Build](docs/BUILD.md) · [Contribute](CONTRIBUTING.md) · [MIT license](LICENSE.txt) · [OpenFX license](third_party/openfx/LICENSE.md)
