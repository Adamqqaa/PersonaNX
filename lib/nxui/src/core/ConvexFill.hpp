#pragma once

#include <nxui/core/Types.hpp>
#include <initializer_list>

namespace nxui::detail {

// Draw a convex fill followed by one continuous, screen-pixel-wide coverage ramp.
// The fan's internal edges share vertices and never receive the transparent ramp.
template <typename Triangle>
void fillConvex(std::initializer_list<Vec2> points, const Color& color, float fringe, Triangle&& emit) {
    const auto count = points.size();
    if (count < 3 || color.a <= 0.f) return;
    const Vec2* p = points.begin();
    float area = 0.f;
    for (std::size_t i = 1; i + 1 < count; ++i) {
        const Vec2 a = p[i] - p[0], b = p[i + 1] - p[0];
        area += a.x * b.y - a.y * b.x;
    }
    if (std::abs(area) < 0.0001f) return;
    const float sign = area > 0.f ? 1.f : -1.f;
    auto normal = [sign](const Vec2& delta) {
        const auto d = delta.normalized();
        return Vec2{sign * d.y, -sign * d.x};
    };
    auto outer = [&](std::size_t i) {
        const auto before = normal(p[i] - p[(i + count - 1) % count]);
        const auto after = normal(p[(i + 1) % count] - p[i]);
        const float dot = before.x * after.x + before.y * after.y;
        return p[i] + (before + after) * (fringe / std::max(0.35f, 1.f + dot));
    };
    for (std::size_t i = 1; i + 1 < count; ++i)
        emit(p[0], color, p[i], color, p[i + 1], color);

    const auto transparent = color.withAlpha(0.f);
    auto outA = outer(0);
    for (std::size_t i = 0; i < count; ++i) {
        const auto j = (i + 1) % count;
        const auto outB = outer(j);
        emit(p[i], color, outA, transparent, outB, transparent);
        emit(p[i], color, outB, transparent, p[j], color);
        outA = outB;
    }
}

} // namespace nxui::detail
