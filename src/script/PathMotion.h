// The fixed route of a moving platform.
#pragma once
#include "engine/Types.h"

struct PathMotion {                                         // lives at GameSubject+0x430
    static constexpr int kHorizontal = 0, kVertical = 1, kEllipse = 2, kNone = 3;

    void update(float time);                                // 0x488700: moves to where it is at this stage time

    bat::Vec2 origin;                                       // +0x00
    bat::Vec2 position;                                     // +0x08
    bat::Vec2 previousPosition;                             // +0x10
    int kind = kNone;                                       // +0x18
    float period = 0.0f;                                    // +0x1c: seconds for one round trip
    float timeScale = 0.0f;                                 // +0x20: speed; the original stores its absolute value
    float phase = 0.0f;                                     // +0x24: seconds, spreads platforms over one route
    float sizeX = 0.0f;                                     // +0x28: length of the route, or radius
    float sizeY = 0.0f;                                     // +0x2c
};
