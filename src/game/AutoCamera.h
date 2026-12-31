// AutoCamera: follows a subject sideways at once and upwards only when it stands on something.
#pragma once
#include "engine/Types.h"

class GameSubject;

class AutoCamera {
public:
    AutoCamera() = default;                                     // 0x4a4b70
    void follow(GameSubject& newSubject);                       // 0x498c80: jumps to it at once
    void update(float dt);                                      // 0x4a4bd0
    void shake(float seconds, int pixels) { shakeTime = seconds; shakeSize = pixels; }

    int viewX() const;                                          // left edge of the screen
    int viewY() const;                                          // 0x4a4f60: top edge, including the shaking
    int subjectX() const;                                       // 0x4a5020: 0 without subject
    int subjectY() const;                                       // 0x4a5080

private:
    void track(float dt);                                       // 0x4a4c40

    GameSubject* subject = nullptr;         // +0x00
    int subjectId = -1;                     // +0x04: subjects are used again, so the number is checked too
    float floorY = 0.0f;                    // +0x08: height where the subject last stood
    float offsetY = -10.0f;                 // +0x0c
    bat::Vec2 view;                         // +0x10: corner of the screen
    int wantedX = 0, wantedY = 0;           // +0x18
    float leadX = 0.0f;                     // +0x20: how far the screen is ahead of the subject
    float lastSubjectX = 0.0f;              // +0x24
    float jumpOffset = 0.0f;                // +0x28: rise while the subject is in the air
    float minSpeedY = 15.0f;                // +0x2c
    float maxSpeedY = 480.0f;               // +0x30
    float maxLeadX = 60.0f;                 // +0x34
    float jumpShare = 0.5f;                 // +0x38: share of a jump that the camera follows
    float shakeTime = 0.0f;                 // +0x3c
    int shakeSize = 0;                      // +0x40
};
