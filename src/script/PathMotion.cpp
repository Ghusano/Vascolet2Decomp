#include "script/PathMotion.h"
#include <cmath>
#include "engine/MathUtil.h"

// 0x488700
void PathMotion::update(float time) {
    previousPosition = position;
    position = origin;
    if (kind != kHorizontal && kind != kVertical && kind != kEllipse) return;

    const float progress = std::fmod(timeScale * time + phase, period) / period;    // 0 .. 1
    if (kind == kEllipse) {         // clockwise, starting at the top
        const float angle = progress * bat::math::kTwoPi;
        position.x = bat::math::sin(angle) * sizeX + origin.x;
        position.y = origin.y - bat::math::cos(angle) * sizeY;
        return;
    }
    // 0x488870: there and back
    const float share = progress <= 0.5f ? progress + progress : progress * -2.0f + 2.0f;
    if (kind == kHorizontal) position.x = share * sizeX + position.x;
    else position.y = share * sizeY + position.y;
}
