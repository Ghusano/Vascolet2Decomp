// Camera: the point of the world that is shown in the middle of the screen.
#pragma once

namespace bat {

class Camera {
public:
    Camera(float startX, float startY);         // inlined in 0x4b8df0: starts at half the picture size
    ~Camera() { current = nullptr; }
    static Camera& instance() { return *current; }

    float x, y;                                 // +0x04

private:
    static Camera* current;                     // 0x5ac0bc
};

}  // namespace bat
