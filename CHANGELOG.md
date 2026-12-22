# Changelog

## 0.08

- Added GPU rendering stages to 14 more effects and transitions. The [GPU guide](docs/GPU.md) lists all 17 accelerated plug-ins and identifies the remaining CPU stages.
- Moved the highlight mask for Rays and the contour extraction and final composite for Edge Rays to the GPU.
- Reused device memory between passes of a render and skipped the extra input copy for tightly packed premultiplied RGBA float frames.
- Prevented invalid straight RGB values at extremely small alpha. Added GPU job counts, CPU comparisons, tile and negative-stride checks to the OpenFX test host.
- Recovered the [November roadmap](docs/ROADMAP.md) and added a checklist for testing in video editors.

## 0.07.2

- Reduced rendering work outside the transformed image and improved preview handle selection in `D_ImageInImage`.
- Accelerated pixel format conversion and bilinear sampling.

## 0.07

- Added ten lighting, compositing, and grain effects.
- Added `D_ImageInImage` with independent, animatable perspective corners and preview handles on compatible hosts.

## 0.06

- Added ten lighting effects, including UltraGlow and GPU-accelerated EdgeRays.
- Integrated Marcel's CPU rendering, OpenCL device selection, and OpenFX test harness changes.

## 0.03

Added five effects, bringing the total to eleven. The six effects from 0.02 retain their identifiers, controls, and renderers.

- `D_UltraZap` generates animated lightning with branching arcs, a luminous core, and a halo.
- `D_PixelSort` sorts runs of pixels by luminance, color channel, or saturation.
- `D_RackDefocus` simulates bokeh with a circular, polygonal, or anamorphic iris.
- `D_LightLeak` simulates light leaks with three profiles and Add or Screen compositing.
- `D_FilmEffect` simulates film looks with color profiles, animated grain, halation, and vignette.

## 0.02

Added five effects and retained `D_Shake` from 0.01.

- `D_LensFlare` generates optical ghosts, halos, and light streaks in three styles.
- `D_Glow` applies bloom to highlights at two scales.
- `D_BlurMoCurves` generates motion blur from position, zoom, and rotation curves.
- `D_DigitalDamage` simulates signal breakup, RGB channel separation, and macroblocking.
- `D_Rays` casts beams from image highlights.

## 0.01

- Introduced `D_Shake` with seeded, repeatable camera movement, translation, rotation, zoom variation, overscan, motion blur, and edge modes.
- Packaged the OpenFX bundle for Windows x64, targeting VEGAS Pro 23 Steam Edition.
