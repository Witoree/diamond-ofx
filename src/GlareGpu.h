#pragma once

#include "Gpu05.h"

namespace diamond::fx {
namespace {

struct GlareParams {
    int x, y, step, width, height, only, screen;
    float r, g, b;
    struct Offset { int x, y; float u, v; } rings[32][3];
};
static_assert(sizeof(GlareParams) == 40 + 32*3*16);

constexpr char kGlareCode[] = R"CLC(
typedef struct { int x,y; float u,v; } Offset;
typedef struct {
    int x,y,step,w,h,only,screen;
    float r,g,b;
    Offset rings[32][3];
} Params;
#define ARGS __global const float4* source, __global float4* output, GpuImageInfo image, \
    __global const Params* p, __global const float* field, __global float4* light, int step

float halo(__global const float* field, int w, int h, int x, int y) {
    return x>=0 && y>=0 && x<w && y<h ? field[(size_t)y*w+x] : 0.0f;
}

__kernel void rings(ARGS) {
    int x = (int)get_global_id(0), y = (int)get_global_id(1);
    int w = p->w, h = p->h;
    size_t at = (size_t)y*w+x;
    float3 color = (float3)(1.24f*field[at]+0.38f*field[at+(size_t)w*h]);
    for (int i = 0; i < 32; ++i) {
        for (int c = 0; c < 3; ++c) {
            Offset t = p->rings[i][c];
            int a = x+t.x, b = y+t.y;
            float lower = halo(field,w,h,a,b)*(1.0f-t.u) + halo(field,w,h,a+1,b)*t.u;
            float upper = halo(field,w,h,a,b+1)*(1.0f-t.u) + halo(field,w,h,a+1,b+1)*t.u;
            color[c] += 0.27f*(lower*(1.0f-t.v) + upper*t.v);
        }
    }
    light[at] = (float4)(color/(1.0f+0.34f*color),0.0f);
}

__kernel void glare(ARGS) {
    int x = image.outX+(int)get_global_id(0), y = image.outY+(int)get_global_id(1);
    GpuImageInfo grid = image;
    grid.srcX = grid.srcY = 0;
    grid.srcWidth = p->w; grid.srcHeight = p->h;
    float u = (x-p->x+0.5f)/p->step-0.5f, v = (y-p->y+0.5f)/p->step-0.5f;
    float3 color = diamond_sample(light,grid,u,v,2).xyz * (float3)(p->r,p->g,p->b);
    float coverage = clamp(fmax(color.x,fmax(color.y,color.z)),0.0f,1.0f);
    float4 base = p->only ? (float4)(0) : diamond_read(source,image,x,y);
    if (p->screen && !p->only) color = fmin(color,1.0f)*(1.0f-clamp(base.xyz,0.0f,1.0f));
    output[get_global_id(1)*image.outWidth+get_global_id(0)] =
        (float4)(base.xyz+color,base.w+(1.0f-base.w)*coverage);
}
)CLC";

} // namespace
} // namespace diamond::fx
