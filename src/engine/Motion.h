// Movement of a point along two independent axes (bat::IndepParticle2), used by the physics code.
#pragma once
#include "engine/MathUtil.h"

namespace bat {

struct AxisMotion {
    float position = 0.0f;                      // +0x00
    float velocity = 0.0f;                      // +0x04
    float acceleration = 0.0f;                  // +0x08
    float force = 0.0f;                         // +0x0c: only for the next step
    float inverseMass = 1.0f;                   // +0x10
    float maxSpeed = math::kMaxFloat;           // +0x14
    float friction = 0.0f;                      // +0x18: speed lost per second

    void step(float dt);                        // 0x4c6d90
    void setVelocity(float v) { velocity = v; math::clampMagnitude(velocity, maxSpeed); }
};

class IndepParticle2 {                          // vtable 0x57966c
public:
    virtual ~IndepParticle2() {}
    virtual void reset() { x = AxisMotion(); y = AxisMotion(); }        // slot 0, 0x4c5420
    AxisMotion x;                               // +0x04
    AxisMotion y;                               // +0x20
};

}  // namespace bat
