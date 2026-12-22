#pragma once

#include "Gpu05.h"

namespace diamond::fx {
namespace {

struct IrisSpan {
    int row, left, right;
    float leftFraction, rightFraction, weight;
};
struct IrisParams {
    int w, h, count, edge;
    float threshold, knee, boost, amount;
};
static_assert(sizeof(IrisSpan) == 24 && sizeof(IrisParams) == 32);

constexpr char kIris[] = R"CLC(
typedef struct { int row,left,right; float lf,rf,weight; } Span;
typedef struct { int w,h,count,edge; float threshold,knee,boost,amount; } Params;
#define ARGS __global const float4* src, __global float4* dst, GpuImageInfo image, \
    __global const Params* p, __global const Span* spans, __global float4* work, int step

float4 boost(float4 pixel, __global const Params* p) {
    if (p->boost > 0 && pixel.w > 0) {
        float l = dot(pixel.xyz,(float3)(0.2126f,0.7152f,0.0722f))/pixel.w;
        pixel.xyz *= 1.0f + p->boost*smoothstep(0.0f,1.0f,(l-p->threshold)/p->knee);
    }
    return pixel;
}

// Integrate the exact area of each source pixel covered by a reduced pixel.
// Integer numerators avoid visible jumps at fractional downsample boundaries.
__kernel void reduce_iris(ARGS) {
    int x = (int)get_global_id(0), y = (int)get_global_id(1);
    size_t at = (size_t)y*p->w+x;
    int w = image.srcWidth, h = image.srcHeight;
    if (w == p->w && h == p->h) {
        work[at] = boost(src[at],p);
        return;
    }
    int x0 = x*w, x1 = x0+w, y0 = y*h, y1 = y0+h;
    float4 sum = 0;
    for (int j = y0/p->h; j*p->h < y1; ++j) {
        float v = (float)(min(y1,(j+1)*p->h)-max(y0,j*p->h))/h;
        for (int i = x0/p->w; i*p->w < x1; ++i) {
            float u = (float)(min(x1,(i+1)*p->w)-max(x0,i*p->w))/w;
            sum += boost(src[(size_t)j*w+i],p)*(u*v);
        }
    }
    work[at] = sum;
}

// Reset the prefix every 64 pixels to preserve precision for narrow irises.
// The area prefilter bounds the span width, so at most two blocks are needed.
__kernel void prefix_iris(ARGS) {
    int first = (int)get_global_id(0)*64;
    int end = min(first+64,p->w);
    size_t row = get_global_id(1)*p->w;
    size_t plane = (size_t)p->w*p->h;
    float4 sum = 0;
    for (int x = first; x < end; ++x) {
        sum += work[row+x];
        work[plane+row+x] = sum;
    }
}

int edge_index(int x, int n, int edge) {
    if (x >= 0 && x < n) return x;
    if (edge == 2) return -1;
    if (edge == 1 || n == 1) return clamp(x,0,n-1);
    int period = 2*(n-1);
    x %= period;
    if (x < 0) x += period;
    return min(x,period-x);
}

__kernel void convolve_iris(ARGS) {
    int x = (int)get_global_id(0)-1, y = (int)get_global_id(1)-1;
    size_t plane = (size_t)p->w*p->h;
    float4 result = 0;
    for (int i = 0; i < p->count; ++i) {
        Span s = spans[i];
        int row = edge_index(y+s.row,p->h,p->edge);
        if (row < 0) continue;
        __global const float4* line = work+(size_t)row*p->w;
        __global const float4* prefix = line+plane;
        int l = x+s.left, r = x+s.right;
        float4 sum = 0;
        if (l >= 0 && r < p->w && r > l) {
            sum = prefix[r-1];
            if ((l>>6) != ((r-1)>>6)) sum += prefix[l|63];
            if ((l&63) != 0) sum -= prefix[l-1];
            sum += line[r]*s.rf - line[l]*s.lf;
        } else {
            for (int j = l; j <= r; ++j) {
                int k = edge_index(j,p->w,p->edge);
                if (k >= 0) sum += line[k]*((j == r ? s.rf : 1.0f) - (j == l ? s.lf : 0.0f));
            }
        }
        result += sum*s.weight;
    }
    work[2*plane+get_global_id(1)*(p->w+2)+get_global_id(0)] = result;
}

__kernel void resolve_iris(ARGS) {
    int x = image.outX+(int)get_global_id(0), y = image.outY+(int)get_global_id(1);
    GpuImageInfo grid = image;
    grid.srcX = grid.srcY = -1;
    grid.srcWidth = p->w+2; grid.srcHeight = p->h+2;
    float u = ((x-image.srcX)+0.5f)*p->w/image.srcWidth-0.5f;
    float v = ((y-image.srcY)+0.5f)*p->h/image.srcHeight-0.5f;
    float4 blur = diamond_sample(work+2*(size_t)p->w*p->h,grid,u,v,2);
    dst[get_global_id(1)*image.outWidth+get_global_id(0)] =
        diamond_read(src,image,x,y)*(1.0f-p->amount) + blur*p->amount;
}
)CLC";

} // namespace
} // namespace diamond::fx
