#pragma once

#include "Gpu05.h"

#include <array>

namespace diamond::fx {
namespace {

struct GlowParams {
    int x, y, w, h;
    int radii[8];
    float threshold, knee, spread;
    int screen, isolated;
    Pixel tint;
};
static_assert(sizeof(GlowParams) == 84);

// The first four separable boxes produce the near glow. Preserve it in the
// output buffer while the optional second four passes widen the same field.
constexpr char kGlowCode[] = R"CLC(
typedef struct {
    int x,y,w,h;
    int radii[8];
    float threshold,knee,spread;
    int screen,isolated;
    float r,g,b,a;
} Params;

#define ARGS __global const float4* source, __global float4* dest, GpuImageInfo image, \
    __global const Params* p, __global const uint* unused, __global float4* work, int step

float4 positive(float4 v) {
    return select((float4)(0), fmax(v, (float4)(0)), isfinite(v));
}
__kernel void highlights(ARGS) {
    int x = (int)get_global_id(0), y = (int)get_global_id(1);
    float4 light = positive(diamond_read(source, image, x+p->x, y+p->y));
    light.w = fmin(light.w, 1.0f);
    float luma = light.w > 0 ? dot(light.xyz, (float3)(0.2126f,0.7152f,0.0722f))/light.w : 0.0f;
    float above = luma - p->threshold;
    float knee = clamp(above + p->knee, 0.0f, 2.0f*p->knee);
    float soft = p->knee > 0 ? knee*knee / (4.0f*p->knee) : 0.0f;
    float fraction = luma > 1.0e-6f ? clamp(fmax(above,soft)/luma, 0.0f, 1.0f) : 0.0f;
    work[(size_t)y*p->w+x] = light*fraction;
}

// A work item slides over 32 outputs. Starting a fresh sum for each span
// limits drift and lets long rows run in parallel, including on 4K images.
__kernel void box(ARGS) {
    int vertical = step & 1;
    int radius = p->radii[step];
    int length = vertical ? p->h : p->w;
    int stride = vertical ? p->w : 1;
    int start = (int)get_global_id(1)*32;
    int end = min(start+32,length);
    size_t base = get_global_id(0)*(vertical ? 1 : p->w);
    size_t plane = (size_t)p->w*p->h;
    __global float4* src = work + base + (vertical ? plane : 0);
    __global float4* dst = work + base + (vertical ? 0 : plane);
    if (radius == 0) {
        for (int i = start; i < end; ++i) dst[i*stride] = src[i*stride];
        return;
    }
    float4 sum = 0;
    int first = max(0,start-radius), last = min(length-1,start+radius);
    if (start < radius) sum += src[0]*(float)(radius-start);
    for (int j = first; j <= last; ++j) sum += src[j*stride];
    if (last < start+radius) sum += src[last*stride]*(float)(start+radius-last);
    float weight = 1.0f/(2.0f*radius+1.0f);
    for (int i = start; i < end; ++i) {
        dst[i*stride] = sum * weight;
        sum += src[min(i+radius+1,length-1)*stride] - src[max(i-radius,0)*stride];
    }
}
__kernel void compose(ARGS) {
    int x = (int)get_global_id(0)+image.outX, y = (int)get_global_id(1)+image.outY;
    size_t at = get_global_id(1)*image.outWidth + get_global_id(0);
    int u = x-p->x, v = y-p->y;
    if (u<0 || v<0 || u>=p->w || v>=p->h) {
        dest[at] = (float4)(0);
        return;
    }
    float4 glow = work[(size_t)v*p->w+u];
    if (step == 0) {
        dest[at] = glow;
        return;
    }
    if (step == 2) glow = dest[at]*(1.0f-p->spread) + glow*p->spread;
    glow = positive(glow) * (float4)(p->r,p->g,p->b,p->a);
    glow.w = clamp(glow.w,0.0f,1.0f);
    if (!p->isolated) {
        float4 base = diamond_read(source,image,x,y);
        if (p->screen) glow.xyz *= fmax((float3)(0),1.0f-base.xyz);
        glow.w *= 1.0f-clamp(base.w,0.0f,1.0f);
        glow += base;
    }
    dest[at] = glow;
}
)CLC";

bool glowGpu(const Context& context, Rect area, int rx, int ry, int ex, int ey,
             const GlowSettings& settings, Pixel tint, float spread) {
    if (!gpuWorthwhile(context)) return false;
    const int w = width(area), h = height(area);
    const int ow = width(context.output.bounds), oh = height(context.output.bounds);
    const auto pixels = static_cast<std::size_t>(w) * h;
    if (pixels > 64u * 1024u * 1024u) return false;
    const GlowParams p{area.x1, area.y1, w, h,
        {(rx+1)/2, (ry+1)/2, rx/2, ry/2, (ex+1)/2, (ey+1)/2, ex/2, ey/2},
        float(settings.threshold), float(std::max(0.0, settings.knee)), spread,
        settings.blend == 1, settings.glowOnly, tint};
    std::array<GpuPass, 11> passes{};
    int count = 0;
    passes[count++] = {"highlights", w, h};
    const bool broad = ex || ey;
    for (int i = 0; i < (broad ? 8 : 4); i += 2) {
        if (i == 4) passes[count++] = {"compose", ow, oh, 0};
        if (p.radii[i] || p.radii[i+1]) {
            passes[count++] = {"box", h, (w+31)/32, i};
            passes[count++] = {"box", w, (h+31)/32, i+1};
        }
    }
    passes[count++] = {"compose", ow, oh, broad ? 2 : 1};
    return runGpuPasses(context, kGlowCode, passes.data(), count, pixels*2*sizeof(Pixel), &p, sizeof(p));
}

} // namespace
} // namespace diamond::fx
