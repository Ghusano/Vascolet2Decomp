// Shape: lines that are shown for one frame. The released game only uses it for debugging displays.
#pragma once
#include "engine/DisplayObject.h"

namespace bat {

class Shape : public DisplayObject {            // vtable 0x5796c0
public:
    void addLine(const Vec2& from, const Vec2& to, const Color& color, int unknown20 = 1);      // 0x4c76f0
    void draw(const Transform& world, const Transform& parent, float alpha) override;  // 0x4c7790: draws and forgets

private:
    struct Line {
        Vec2 from, to;                          // +0x00, +0x08
        Color color;                            // +0x10
        int unknown20;                          // +0x20: handed to the renderer, which ignores it
        bool smooth = false;                    // +0x24: also ignored
        BlendMode blendMode = BlendMode::Alpha; // +0x28
    };
    std::list<Line> lines;                      // +0x94
};

}  // namespace bat
