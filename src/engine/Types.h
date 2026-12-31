// Small value types shared by the whole project.
#pragma once
#include <cstdint>
#include <string>

namespace bat {

struct Vec2 {
    float x = 0.0f, y = 0.0f;
};

// Axis-aligned rectangle: position plus size (the original stores x, y, w, h).
struct Rect {
    float x = 0.0f, y = 0.0f, w = 0.0f, h = 0.0f;
};

// Colour as four floats, in the order the original keeps them at DisplayObject+0x18.
struct Color {
    float r = 1.0f, g = 1.0f, b = 1.0f, a = 1.0f;
};

// 2D affine transform: x' = a*x + c*y + tx,  y' = b*x + d*y + ty.
struct Transform {
    float a = 1.0f, b = 0.0f, c = 0.0f, d = 1.0f, tx = 0.0f, ty = 0.0f;
};

}  // namespace bat
