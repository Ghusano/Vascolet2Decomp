#include "engine/Shape.h"
#include "engine/Renderer.h"

namespace bat {

// 0x4c76f0
void Shape::addLine(const Vec2& from, const Vec2& to, const Color& color, int unknown20) {
    Line line;
    line.from = from;
    line.to = to;
    line.color = color;
    line.unknown20 = unknown20;
    lines.push_back(line);
}

// 0x4c7790
void Shape::draw(const Transform& world, const Transform&, float totalAlpha) {
    for (Line& line : lines) {
        line.color.a = totalAlpha;
        Renderer::instance().drawLine(line.from, line.to, world, line.color, line.blendMode);
    }
    lines.clear();
}

}  // namespace bat
