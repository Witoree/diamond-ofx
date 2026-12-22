#pragma once

#include "Parallel.h"
#include "Shake.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <vector>

#if defined(_M_X64) || defined(__x86_64__)
#include <xmmintrin.h>
#endif

namespace diamond::fx {

struct Pixel {
    float r = 0, g = 0, b = 0, a = 0;
};

inline int width(Rect bounds) { return std::max(0, bounds.x2 - bounds.x1); }
inline int height(Rect bounds) { return std::max(0, bounds.y2 - bounds.y1); }

class Image {
public:
    Rect bounds{};

    Image() = default;
    explicit Image(Rect area) : bounds(area), stride_(width(area)),
        pixels_(static_cast<std::size_t>(stride_) * height(area)) {}

    // An OpenFX input stays valid through render. Read tightly packed,
    // premultiplied RGBA floats in place, even if the pointer is unaligned.
    static Image borrow(Rect area, const void* packed) {
        Image view;
        view.bounds = area;
        view.stride_ = width(area);
        view.borrowed_ = static_cast<const std::byte*>(packed);
        return view;
    }
    bool borrowed() const { return borrowed_ != nullptr; }
    const std::byte* bytes() const {
        return borrowed_ ? borrowed_ : reinterpret_cast<const std::byte*>(pixels_.data());
    }

    Pixel& pixel(int x, int y) { return pixels_[index(x, y)]; }
    Pixel* data() { return pixels_.data(); }

    Pixel read(int x, int y) const
    {
        if (x < bounds.x1 || x >= bounds.x2 || y < bounds.y1 || y >= bounds.y2) {
            return {};
        }
        return load(index(x, y));
    }

    Pixel sample(double x, double y, Edge edge = Edge::Transparent) const
    {
        if (!borrowed_ && pixels_.empty()) {
            return {};
        }
        x = extend(x, bounds.x1, bounds.x2, edge);
        y = extend(y, bounds.y1, bounds.y2, edge);
        if (!(x > bounds.x1 - 1.0 && x < bounds.x2
           && y > bounds.y1 - 1.0 && y < bounds.y2)) {
            return {};
        }

        const int left = static_cast<int>(x >= 0.0 ? x : std::floor(x));
        const int bottom = static_cast<int>(y >= 0.0 ? y : std::floor(y));
        const auto u = static_cast<float>(x - left);
        const auto v = static_cast<float>(y - bottom);
        if (left >= bounds.x1 && left < bounds.x2 - 1
            && bottom >= bounds.y1 && bottom < bounds.y2 - 1) {
            const auto i = index(left, bottom);
            return bilinear(load(i), load(i + 1), load(i + stride_), load(i + stride_ + 1), u, v);
        }
        return bilinear(read(left, bottom), read(left + 1, bottom),
                        read(left, bottom + 1), read(left + 1, bottom + 1), u, v);
    }

private:
    int stride_ = 0;
    std::vector<Pixel> pixels_;
    const std::byte* borrowed_ = nullptr;

    Pixel load(std::size_t i) const {
        Pixel result;
        std::memcpy(&result, bytes() + i * sizeof(Pixel), sizeof(Pixel));
        return result;
    }

    std::size_t index(int x, int y) const
    {
        return static_cast<std::size_t>(y - bounds.y1) * stride_ + (x - bounds.x1);
    }

    static double extend(double position, int low, int high, Edge edge)
    {
        const double span = static_cast<double>(high) - low - 1.0;
        const double relative = position - low;
        if (edge == Edge::Transparent || (relative >= 0 && relative <= span)) {
            return position;
        }
        if (edge == Edge::Clamp) {
            return std::clamp(position, static_cast<double>(low), high - 1.0);
        }
        if (span == 0) {
            return low;
        }
        const double period = 2.0 * span;
        double offset = std::fmod(relative, period);
        if (offset < 0) {
            offset += period;
        }
        return low + std::min(offset, period - offset);
    }

    static Pixel bilinear(const Pixel& p, const Pixel& q, const Pixel& r, const Pixel& s, float u, float v)
    {
        const float a = (1 - u) * (1 - v);
        const float b = u * (1 - v);
        const float c = (1 - u) * v;
        const float d = u * v;
#if defined(_M_X64) || defined(__x86_64__)
        static_assert(sizeof(Pixel) == sizeof(__m128));
        const auto weighted = [](const Pixel& pixel, float weight) {
            __m128 channels;
            std::memcpy(&channels, &pixel, sizeof(channels));
            return _mm_mul_ps(channels, _mm_set1_ps(weight));
        };
        const __m128 top = _mm_add_ps(weighted(p, a), weighted(q, b));
        // Match the scalar addition order in all four channels.
        const __m128 sum = _mm_add_ps(_mm_add_ps(top, weighted(r, c)), weighted(s, d));
        Pixel result;
        std::memcpy(&result, &sum, sizeof(result));
        return result;
#else
        return {
            p.r * a + q.r * b + r.r * c + s.r * d,
            p.g * a + q.g * b + r.g * c + s.g * d,
            p.b * a + q.b * b + r.b * c + s.b * d,
            p.a * a + q.a * b + r.a * c + s.a * d
        };
#endif
    }
};

struct Context {
    const Image& source;
    Image& output;
    Rect frame;
    double pixelAspect;
    double timeFrames;
    double fps;
    bool (*abort)(void*);
    void* abortContext;

    bool cancelled() const { return abort && abort(abortContext); }
};

// Calls row(y) for every y in [begin, end) from several threads and stops
// early once the host cancels. A row may only write state that belongs to it.
template <typename Row>
void forEachRow(const Context& context, int begin, int end, const Row& row) {
    parallelBands(begin, end, [&](int first, int last) {
        for (int y = first; y < last; ++y) {
            if (context.cancelled()) {
                return;
            }
            row(y);
        }
    });
}

struct LensFlareSettings {
    double centerX, centerY, brightness, size, streak, halo, ghosts, rotation;
    double red, green, blue;
    int style;
    bool flareOnly;
};

struct GlowSettings {
    double threshold, knee, radius, intensity, spread, red, green, blue;
    int blend;
    bool glowOnly;
};

struct BlurTransform {
    double shiftX, shiftY, zoom, angle, centerX, centerY;
};

struct BlurSettings {
    double shutterDuration, shutterShift, exposureBias;
    int samples;
    Edge edge;
    bool blurOnly;
    BlurTransform (*evaluate)(void*, double);
    void* evalContext;
};

struct DamageSettings {
    double amount, frequency, displacement, chroma, blocks, scanlines, noise, dropout;
    int seed;
};

struct RaysSettings {
    double centerX, centerY, length, brightness, threshold, softness, decay;
    double red, green, blue;
    int samples;
    bool raysOnly;
};

struct ZapSettings {
    double startX, startY, endX, endY, bend, brightness, coreWidth, glowRadius;
    double jaggedness, branching, speed, red, green, blue;
    int bolts, detail, seed;
    bool boltOnly;
};

struct PixelSortSettings {
    double low, high, angle, mix, minLength, maxLength, fragmentation;
    int key, seed;
    bool descending, outside;
};

struct DefocusSettings {
    double radius, roundness, rotation, aspect, highlightThreshold, highlightBoost, mix;
    int blades, samples;
    Edge edge;
};

struct LightLeakSettings {
    double centerX, centerY, brightness, size, softness, angle, speed, drift, phase;
    double red, green, blue;
    int style, blend, seed;
    bool leakOnly;
};

struct FilmSettings {
    double exposure, contrast, fade, saturation, warmth, grain, grainSize;
    double halation, halationRadius, vignette, mix;
    int profile, seed;
};

void renderLensFlare(const Context&, const LensFlareSettings&);
void renderGlow(const Context&, const GlowSettings&);
void renderBlurMoCurves(const Context&, const BlurSettings&);
void renderDigitalDamage(const Context&, const DamageSettings&);
void renderRays(const Context&, const RaysSettings&);
bool renderRaysGpu(const Context&, const RaysSettings&, double dx = 0, double dy = 0, bool screen = false);
void renderUltraZap(const Context&, const ZapSettings&);
void renderPixelSort(const Context&, const PixelSortSettings&);
void renderRackDefocus(const Context&, const DefocusSettings&);
void renderLightLeak(const Context&, const LightLeakSettings&);
void renderFilmEffect(const Context&, const FilmSettings&);

} // namespace diamond::fx
