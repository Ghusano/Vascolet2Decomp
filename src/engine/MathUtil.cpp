#include "engine/MathUtil.h"
#include <cmath>

namespace bat {
namespace math {

// 0x4bafa0
float abs(float v) { return std::fabs(v); }

// 0x4bafc0
float floor(float v) { return static_cast<float>(std::floor(static_cast<double>(v))); }

// 0x4bb0a0
float max(float a, float b) { return a < b ? b : a; }

float sign(float v) { return v > 0.0f ? 1.0f : (v < 0.0f ? -1.0f : 0.0f); }

float sin(float v) { return static_cast<float>(std::sin(static_cast<double>(v))); }
float cos(float v) { return static_cast<float>(std::cos(static_cast<double>(v))); }

// 0x4bb0d0
float wrapAngle(float radians) {
    while (radians < -kPi) radians += kTwoPi;
    while (radians > kPi) radians -= kTwoPi;
    return radians;
}

// 0x4c6cd0
void clampMagnitude(float& v, float limit) {
    if (abs(v) > limit) v = sign(v) * limit;
}

// 0x4c6a70
float easeInOutCubic(float t) {
    if (t < 0.5f) {
        const float d = t + t;
        return d * d * d * 0.5f;
    }
    const float d = 1.0f - ((t - 0.5f) + (t - 0.5f));
    return (1.0f - d * d * d) * 0.5f + 0.5f;
}

// 0x4ba150
float length(const Vec2& v) { return std::sqrt(v.x * v.x + v.y * v.y); }

// 0x4ba0d0
void normalize(Vec2& v) {
    const float factor = 1.0f / length(v);
    v.x *= factor;
    v.y *= factor;
}

// 0x4baee0
bool contains(const Rect& r, const Vec2& p) {
    return p.x >= r.x && p.x <= r.x + r.w && p.y >= r.y && p.y <= r.y + r.h;
}

// 0x4baf30
bool overlaps(const Rect& a, const Rect& b) {
    return a.x < b.x + b.w && b.x < a.x + a.w && a.y < b.y + b.h && b.y < a.y + a.h;
}

// 0x4c85f0
Transform makeTransform(const Vec2& scale, float rotation, const Vec2& position) {
    const float c = cos(rotation), s = sin(rotation);
    Transform t;
    t.a = c * scale.x;
    t.b = s * scale.x;
    t.c = -s * scale.y;
    t.d = c * scale.y;
    t.tx = position.x;
    t.ty = position.y;
    return t;
}

// 0x4c8380
Transform combine(const Transform& outer, const Transform& inner) {
    Transform t;
    t.a = outer.a * inner.a + outer.c * inner.b;
    t.b = outer.d * inner.b + outer.b * inner.a;
    t.c = inner.c * outer.a + outer.c * inner.d;
    t.d = inner.c * outer.b + inner.d * outer.d;
    t.tx = inner.tx * outer.a + outer.c * inner.ty + outer.tx;
    t.ty = inner.tx * outer.b + inner.ty * outer.d + outer.ty;
    return t;
}

// 0x4c84f0
void rotate(Transform& t, float radians) {
    const float c = cos(radians), s = sin(radians);
    const Transform o = t;
    t.a = o.a * c - s * o.b;
    t.b = c * o.b + s * o.a;
    t.c = o.c * c - o.d * s;
    t.d = o.c * s + o.d * c;
    t.tx = o.tx * c - s * o.ty;
    t.ty = o.tx * s + o.ty * c;
}

// 0x4c84a0
void scale(Transform& t, float sx, float sy) {
    t.a *= sx;
    t.b *= sy;
    t.c *= sx;
    t.d *= sy;
    t.tx *= sx;
    t.ty *= sy;
}

Vec2 apply(const Transform& t, const Vec2& p) {
    Vec2 r;
    r.x = p.x * t.a + p.y * t.c + t.tx;
    r.y = p.y * t.d + p.x * t.b + t.ty;
    return r;
}

}  // namespace math
}  // namespace bat
