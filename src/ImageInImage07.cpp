#include "ImageInImage07.h"

namespace diamond::fx {
namespace {

constexpr double radians = 0.017453292519943295;

PicturePoint operator-(PicturePoint a, PicturePoint b) { return {a.x - b.x, a.y - b.y}; }
double cross(PicturePoint a, PicturePoint b) { return a.x * b.y - a.y * b.x; }

PicturePoint sizeOf(const PictureSettings& settings, double canvasAspect, double sourceAspect) {
    return {settings.scale * std::min(canvasAspect, sourceAspect),
            settings.scale * std::min(1.0, canvasAspect / sourceAspect)};
}

struct Projection {
    std::array<double, 9> inverse{};

    bool fromQuad(const PictureQuad& quad) {
        if (!validPictureQuad(quad)) {
            return false;
        }
        const auto p0 = quad[3];
        const auto p1 = quad[2];
        const auto p2 = quad[1];
        const auto p3 = quad[0];
        const auto first = p1 - p2;
        const auto second = p3 - p2;
        const auto diagonal = (p0 - p1) - (p3 - p2);
        const double denominator = cross(first, second);
        if (std::abs(denominator) < 1.0e-12) {
            return false;
        }
        const double g = cross(diagonal, second) / denominator;
        const double h = cross(first, diagonal) / denominator;
        const double a = p1.x * (1 + g) - p0.x;
        const double b = p3.x * (1 + h) - p0.x;
        const double c = p0.x;
        const double d = p1.y * (1 + g) - p0.y;
        const double e = p3.y * (1 + h) - p0.y;
        const double f = p0.y;
        inverse = {e - f*h, c*h - b, b*f - c*e,
                   f*g - d, a - c*g, c*d - a*f,
                   d*h - e*g, b*g - a*h, a*e - b*d};
        return true;
    }

    PicturePoint sourcePoint(double x, double y) const {
        const double w = inverse[6]*x + inverse[7]*y + inverse[8];
        if (std::abs(w) < 1.0e-12) {
            return {-2, -2};
        }
        return {(inverse[0]*x + inverse[1]*y + inverse[2]) / w,
                (inverse[3]*x + inverse[4]*y + inverse[5]) / w};
    }
};

struct Boundary {
    double dx, dy, constant, halfPixel;
    double distance(double x, double y) const { return dx*x + dy*y + constant; }
};

std::array<Boundary, 4> boundaries(const PictureQuad& quad, double columns, double rows, double par) {
    std::array<Boundary, 4> edges{};
    const double displayWidth = columns * par;
    const double inward = cross(quad[1] - quad[0], quad[2] - quad[1]) < 0 ? -1.0 : 1.0;
    for (std::size_t i = 0; i < quad.size(); ++i) {
        const auto point = quad[i];
        const auto vector = quad[(i + 1) % quad.size()] - point;
        const double length = std::hypot(vector.x * displayWidth, vector.y * rows);
        const double dx = -inward * vector.y * rows * displayWidth / length;
        const double dy = inward * vector.x * displayWidth * rows / length;
        const double halfPixel = 0.5 * (std::abs(dx)/columns + std::abs(dy)/rows);
        edges[i] = {dx, dy, -dx*point.x - dy*point.y, halfPixel};
    }
    return edges;
}

float coverage(const Boundary& edge, double x, double y, double feather) {
    const double distance = edge.distance(x, y);
    if (feather <= 0) {
        return static_cast<float>(std::clamp((edge.halfPixel + distance) / (2 * edge.halfPixel), 0.0, 1.0));
    }
    const auto t = static_cast<float>(std::clamp((edge.halfPixel + distance) / (edge.halfPixel + feather), 0.0, 1.0));
    return t*t*(3.0f - 2.0f*t);
}

bool rowRange(const std::array<Boundary, 4>& edges, Rect frame, Rect window, double y,
              int& first, int& last) {
    double low = window.x1;
    double high = window.x2;
    for (const auto& edge : edges) {
        const double remaining = edge.dy*y + edge.constant + edge.halfPixel;
        if (edge.dx == 0) {
            if (remaining <= 0) {
                return false;
            }
            continue;
        }
        const double crossing = frame.x1 - 0.5 - remaining/edge.dx * width(frame);
        // Keep an extra pixel on each side of the mathematical support. Coverage
        // below still makes the final decision using the original arithmetic.
        if (edge.dx > 0) {
            low = std::max(low, std::floor(crossing) - 1.0);
        } else {
            high = std::min(high, std::ceil(crossing) + 2.0);
        }
    }
    if (!(low < high)) {
        return false;
    }
    first = static_cast<int>(low);
    last = static_cast<int>(high);
    return true;
}

int samplingTaps(double scale) {
    return scale >= 4.0 ? 4 : scale >= 2.6 ? 3 : scale > 1.12 ? 2 : 1;
}

void add(Pixel& result, Pixel sample, float weight) {
    result.r += sample.r * weight;
    result.g += sample.g * weight;
    result.b += sample.b * weight;
    result.a += sample.a * weight;
}

} // namespace

PictureQuad pictureQuad(const PictureSettings& settings, double canvasAspect, double sourceAspect) {
    const auto size = sizeOf(settings, canvasAspect, sourceAspect);
    const double cosine = std::cos(settings.rotation * radians);
    const double sine = std::sin(settings.rotation * radians);
    auto points = settings.perspective ? settings.corners : pictureDefaultCorners;
    for (auto& point : points) {
        const double x = (point.x - 0.5) * size.x;
        const double y = (point.y - 0.5) * size.y;
        point = {settings.center.x + (x*cosine - y*sine) / canvasAspect,
                 settings.center.y + x*sine + y*cosine};
    }
    return points;
}

PicturePoint pictureLocalPoint(const PictureSettings& settings, double canvasAspect, double sourceAspect,
                               PicturePoint canvasPoint) {
    const auto size = sizeOf(settings, canvasAspect, sourceAspect);
    const double cosine = std::cos(settings.rotation * radians);
    const double sine = std::sin(settings.rotation * radians);
    const double x = (canvasPoint.x - settings.center.x) * canvasAspect;
    const double y = canvasPoint.y - settings.center.y;
    return {(x*cosine + y*sine) / size.x + 0.5, (y*cosine - x*sine) / size.y + 0.5};
}

bool validPictureQuad(const PictureQuad& quad) {
    double last = 0;
    for (std::size_t i = 0; i < quad.size(); ++i) {
        const auto direction = quad[(i + 1) % 4] - quad[i];
        const auto next = quad[(i + 2) % 4] - quad[(i + 1) % 4];
        const double turn = cross(direction, next);
        if (!std::isfinite(turn) || std::abs(turn) < 1.0e-10 || turn*last < 0) {
            return false;
        }
        last = turn;
    }
    return true;
}

void renderImageInImage(const Context& context, const PictureSettings& settings) {
    const Rect input = context.source.bounds;
    const Rect frame = context.frame;
    const Rect window = context.output.bounds;
    const double columns = width(frame);
    const double rows = height(frame);
    const int sourceWidth = width(input);
    const int sourceHeight = height(input);
    if (columns <= 0 || rows <= 0 || sourceWidth <= 0 || sourceHeight <= 0 || settings.opacity <= 0) {
        return;
    }

    const bool defaultCorners = !settings.perspective
        || std::equal(settings.corners.begin(), settings.corners.end(), pictureDefaultCorners.begin(),
                      [](PicturePoint a, PicturePoint b) { return a.x == b.x && a.y == b.y; });
    if (settings.scale == 1 && settings.center.x == 0.5 && settings.center.y == 0.5
        && settings.rotation == 0 && settings.opacity == 1 && settings.feather <= 0
        && defaultCorners && sourceWidth == columns && sourceHeight == rows) {
        const Rect copy{std::max(frame.x1, window.x1), std::max(frame.y1, window.y1),
                        std::min(frame.x2, window.x2), std::min(frame.y2, window.y2)};
        if (copy.x1 < copy.x2) {
            forEachRow(context, copy.y1, copy.y2, [&](int y) {
                const auto* source = context.source.bytes()
                    + (static_cast<std::size_t>(y-frame.y1)*sourceWidth + (copy.x1-frame.x1))*sizeof(Pixel);
                auto* destination = context.output.data()
                    + static_cast<std::size_t>(y-window.y1)*width(window) + (copy.x1-window.x1);
                std::memcpy(destination, source, static_cast<std::size_t>(width(copy))*sizeof(Pixel));
            });
        }
        return;
    }
    const double par = std::clamp(context.pixelAspect, 0.01, 100.0);
    const auto quad = pictureQuad(settings, columns*par/rows,
                                  static_cast<double>(sourceWidth)*par/sourceHeight);
    Projection projection;
    if (!projection.fromQuad(quad)) {
        return;
    }
    const auto edges = boundaries(quad, columns, rows, par);
    const double feather = rows * settings.feather * 0.01;
    const float opacity = static_cast<float>(settings.opacity);
    const auto sample = [&](PicturePoint point) {
        const double srcX = input.x1 + std::clamp(point.x, 0.0, 1.0)*sourceWidth - 0.5;
        const double srcY = input.y1 + std::clamp(point.y, 0.0, 1.0)*sourceHeight - 0.5;
        return context.source.sample(srcX, srcY, Edge::Clamp);
    };
    const auto density = [sourceWidth, sourceHeight](PicturePoint a, PicturePoint b) {
        return std::max(std::abs(a.x-b.x)*sourceWidth, std::abs(a.y-b.y)*sourceHeight);
    };
    const bool affine = projection.inverse[6] == 0 && projection.inverse[7] == 0
        && std::abs(projection.inverse[8]) >= 1.0e-12;
    int fixedTaps = settings.quality == 0 ? 1 : 0;
    std::array<std::array<PicturePoint, 16>, 4> affineOffsets{};
    if (affine) {
        const auto& matrix = projection.inverse;
        const double scale = std::max({std::abs(matrix[0]/matrix[8]/columns)*sourceWidth,
                                       std::abs(matrix[3]/matrix[8]/columns)*sourceHeight,
                                       std::abs(matrix[1]/matrix[8]/rows)*sourceWidth,
                                       std::abs(matrix[4]/matrix[8]/rows)*sourceHeight});
        // Threshold-adjacent transforms retain the per-pixel decision, including
        // its rounding, so adaptive sampling keeps the same number of taps.
        const double tolerance = 1.0e-6 * std::max(1.0, scale);
        if (settings.quality != 0 && std::abs(scale - 1.12) > tolerance
            && std::abs(scale - 2.6) > tolerance && std::abs(scale - 4.0) > tolerance) {
            fixedTaps = samplingTaps(scale);
        }
        for (int taps = 2; taps <= 4; ++taps) {
            for (int ty = 0; ty < taps; ++ty) {
                const double dy = ((ty+0.5)/taps - 0.5) / rows;
                for (int tx = 0; tx < taps; ++tx) {
                    const double dx = ((tx+0.5)/taps - 0.5) / columns;
                    affineOffsets[taps-1][ty*taps+tx] = {
                        (matrix[0]*dx + matrix[1]*dy) / matrix[8],
                        (matrix[3]*dx + matrix[4]*dy) / matrix[8]};
                }
            }
        }
    }
    std::vector<double> columnCoordinates(static_cast<std::size_t>(width(window)));
    for (int x = window.x1; x < window.x2; ++x) {
        columnCoordinates[static_cast<std::size_t>(x-window.x1)]
            = (static_cast<double>(x) - frame.x1 + 0.5) / columns;
    }
    forEachRow(context, window.y1, window.y2, [&](int y) {
        const double v = (static_cast<double>(y) - frame.y1 + 0.5) / rows;
        int first, last;
        if (!rowRange(edges, frame, window, v, first, last)) {
            return;
        }
        for (int x = first; x < last; ++x) {
            const double u = columnCoordinates[static_cast<std::size_t>(x-window.x1)];
            const float alpha = std::min({coverage(edges[0], u, v, feather), coverage(edges[1], u, v, feather),
                                          coverage(edges[2], u, v, feather), coverage(edges[3], u, v, feather)}) * opacity;
            if (alpha <= 0) {
                continue;
            }
            const auto center = projection.sourcePoint(u, v);
            int taps = fixedTaps;
            if (taps == 0) {
                const double scale = std::max(density(center, projection.sourcePoint(u+1/columns, v)),
                                              density(center, projection.sourcePoint(u, v+1/rows)));
                taps = samplingTaps(scale);
            }
            Pixel result{};
            const float weight = alpha / static_cast<float>(taps*taps);
            if (taps == 1) {
                add(result, sample(center), weight);
                context.output.pixel(x, y) = result;
                continue;
            }
            if (affine) {
                for (int tap = 0; tap < taps*taps; ++tap) {
                    const auto offset = affineOffsets[taps-1][tap];
                    add(result, sample({center.x + offset.x, center.y + offset.y}), weight);
                }
                context.output.pixel(x, y) = result;
                continue;
            }
            for (int ty = 0; ty < taps; ++ty) {
                const double sampleY = v + ((ty+0.5)/taps - 0.5) / rows;
                for (int tx = 0; tx < taps; ++tx) {
                    const double sampleX = u + ((tx+0.5)/taps - 0.5) / columns;
                    add(result, sample(projection.sourcePoint(sampleX, sampleY)), weight);
                }
            }
            context.output.pixel(x, y) = result;
        }
    });
}

} // namespace diamond::fx
