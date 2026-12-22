#pragma once

#include "Effects.h"

namespace diamond::fx {

// All passes in a job share the source, output and a private device workspace.
// The in-order queue makes writes visible to the next pass without a host copy.
struct GpuPass {
    const char* kernel;
    int columns, rows;
    int step = 0;
};

bool gpuWorthwhile(Rect window, std::size_t minimumPixels = 65536);
inline bool gpuWorthwhile(const Context& context, std::size_t minimumPixels = 65536) {
    return gpuWorthwhile(context.output.bounds, minimumPixels);
}

struct ExposureGpuSample {
    float xx, xy, tx, yx, yy, ty, weight;
};
bool runExposureGpu(const Context& context, const ExposureGpuSample* samples, int count, Edge edge);
bool tryShakeGpu(ImageView source, MutableImageView destination, Rect frame, Rect window,
                 Depth depth, int components, bool straightAlpha, const ExposureGpuSample* samples,
                 int count, Edge edge, bool (*abort)(void*), void* abortContext);
bool runGpuPasses(const Context& context, const char* programSource,
                  const GpuPass* passes, std::size_t count, std::size_t scratchBytes,
                  const void* params, std::size_t paramBytes,
                  const void* extra = nullptr, std::size_t extraBytes = 0);

// Chooses an available OpenCL GPU and transfers ordinary CPU-memory OFX frames.
// Returns false so the caller can render on CPU.
bool runGpu05(const Context& context, const char* programSource, const char* kernelName,
              const void* params, std::size_t paramBytes,
              const void* extra = nullptr, std::size_t extraBytes = 0);

// Called by the host's explicit unload action, outside the DLL loader lock.
void releaseGpu05();

} // namespace diamond::fx
