# Diamond OFX v0.08 for Windows x64

This build keeps the existing 48 filters and four transitions. It adds OpenCL rendering to 14 more plug-ins and moves the highlight and edge masks for Rays and Edge Rays onto the GPU. The driver compiles kernels on first use. Previewing an effect a second time gives a better sense of steady performance.

## Install or roll back

1. Close VEGAS and any other OpenFX hosts.
2. Move any previous `Diamond.ofx.bundle` outside the OFX plug-in directory, including copies inside versioned folders.
3. Extract the ZIP. Copy the entire `Diamond.ofx.bundle` to `C:\Program Files\Common Files\OFX\Plugins\`.
4. Reopen VEGAS and look under **Video FX → Diamond** or **Transitions → Diamond**.
5. To roll back, close the editor and replace this bundle with the backup.

## Testing and compatibility

This unsigned build was tested on an NVIDIA GeForce RTX 5060 Ti in the Diamond OpenFX test host. Validation in VEGAS Pro 23 Steam and Resolve is pending. Use a copy of your project when trying the build. The CPU renderer is available automatically if OpenCL fails. See `GPU.md` for the full list and troubleshooting steps.

Diamond uses the MIT license. The OpenFX headers use the BSD 3-Clause license. Both licenses are included in the Win64 package.
