// Small maths helpers. The original keeps the constants in a lazily created object (0x4bb020: largest float, 32767,
// pi and its multiples); here they are plain constants.
//
// Precision: Direct3D 9 puts the x87 unit in 24-bit mode, so the original calculates in *float* precision even where
// its constants are doubles. Use float arithmetic (0.5f, not 0.5) everywhere to get the same results.
#pragma once
#include "engine/Types.h"

namespace bat {
namespace math {

constexpr float kMaxFloat = 3.4028234663852886e38f;
constexpr float kPi = 3.14159265358979f;
constexpr float kTwoPi = kPi + kPi;
constexpr float kHalfPi = kPi * 0.5f;
constexpr float kRadToDeg = 180.0f / kPi;
constexpr float kDegToRad = kPi / 180.0f;

float abs(float v);                         // 0x4bafa0
float floor(float v);                       // 0x4bafc0
inline float round(float v) { return floor(v + 0.5f); }  // the original's usual floor(x + 0.5)
float max(float a, float b);                // 0x4bb0a0
float sign(float v);                        // -1, 0 or 1 (always inlined in the original)
float sin(float v);                         // 0x5342d0 rounded to float
float cos(float v);                         // 0x534400 rounded to float
float wrapAngle(float radians);             // 0x4bb0d0: into (-pi, pi]
void clampMagnitude(float& v, float limit); // 0x4c6cd0
float easeInOutCubic(float t);              // 0x4c6a70: 0..1 -> 0..1, slow at both ends

float length(const Vec2& v);                // 0x4ba150
void normalize(Vec2& v);                    // 0x4ba0d0: a zero vector gives NaN, as in the original

bool contains(const Rect& r, const Vec2& p);        // 0x4baee0: borders included
bool overlaps(const Rect& a, const Rect& b);        // 0x4baf30: touching borders do not count

// --- 2D transforms ---
Transform makeTransform(const Vec2& scale, float rotation, const Vec2& position);  // 0x4c85f0
Transform combine(const Transform& outer, const Transform& inner);  // 0x4c8380: inner is applied first
void rotate(Transform& t, float radians);           // 0x4c84f0: rotates after t
void scale(Transform& t, float sx, float sy);       // 0x4c84a0: scales after t
Vec2 apply(const Transform& t, const Vec2& p);

}  // namespace math
}  // namespace bat
