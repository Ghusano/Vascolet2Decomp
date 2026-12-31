#include "engine/Motion.h"

namespace bat {

// 0x4c6d90
void AxisMotion::step(float dt) {
    const float a = inverseMass * force + acceleration;
    force = 0.0f;

    float distance = velocity * dt + dt * dt * 0.5f * a;
    math::clampMagnitude(distance, dt * maxSpeed);
    position += distance;

    velocity += dt * a;
    const float slowing = dt * friction;
    if (slowing >= math::abs(velocity)) {
        velocity = 0.0f;
    } else {
        velocity -= math::sign(velocity) * slowing;
        math::clampMagnitude(velocity, maxSpeed);
    }
}

}  // namespace bat
