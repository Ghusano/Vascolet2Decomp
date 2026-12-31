#include "engine/Sprite.h"
#include "engine/MathUtil.h"
#include "engine/Mouse.h"
#include "engine/Renderer.h"

namespace bat {

// 0x4c4d90
void Sprite::draw(const Transform& world, const Transform&, float totalAlpha) {
    if (image.texture && image.rect.w > 0.0f && image.rect.h > 0.0f)
        Renderer::instance().drawImage(image, world, totalAlpha, color, colorMode, blendMode, smooth);
}

// 0x4c4e60
bool Sprite::hitTest(const Transform& inverse, const Vec2& mouse) {
    const float w = image.rect.w, h = image.rect.h;
    if (!image.texture || w == 0.0f || h == 0.0f) return false;
    Transform t = inverse;
    t.tx += -(w * 0.5f - image.registration.x);
    t.ty += -(0.5f * h - image.registration.y);
    math::scale(t, 1.0f / w, 1.0f / h);
    const Vec2 p = math::apply(t, mouse);
    return p.x >= -0.5f && p.x <= 0.5f && p.y >= -0.5f && p.y <= 0.5f;
}

// 0x4c4fe0
void Sprite::onMousePress() {
    if (!draggable) return;
    const Vec2 mouse = Mouse::toWorld(Mouse::instance().position);
    dragOffset.x = x - mouse.x;
    dragOffset.y = y - mouse.y;
}

// 0x4c4e10
void Sprite::drag(Transform&) {
    const Vec2 mouse = Mouse::toWorld(Mouse::instance().position);
    x = mouse.x + dragOffset.x;
    y = mouse.y + dragOffset.y;
}

}  // namespace bat
