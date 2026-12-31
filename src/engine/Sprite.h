// Sprite: a DisplayObject that shows one picture.
#pragma once
#include "engine/DisplayObject.h"
#include "engine/ImageMap.h"

namespace bat {

class Sprite : public DisplayObject {           // vtable 0x579600
public:
    Sprite() {}                                 // 0x4c4cf0
    void setImage(const Image& newImage) { image = newImage; }          // 0x4c4d50
    void setFrame(const SpriteFrame* frame) { image = *frame; }         // same function, called with a pointer

    void draw(const Transform& world, const Transform& parent, float alpha) override;  // 0x4c4d90
    void onMousePress() override;                                       // 0x4c4fe0: remembers where it was grabbed
    bool hitTest(const Transform& inverse, const Vec2& mouse) override; // 0x4c4e60: inside the rectangle
    void drag(Transform& world) override;                               // 0x4c4e10: follows the mouse

    Image image;                                // +0x94
    Vec2 dragOffset;                            // +0xb0
};

}  // namespace bat
