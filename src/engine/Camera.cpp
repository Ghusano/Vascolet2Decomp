#include "engine/Camera.h"

namespace bat {

Camera* Camera::current = nullptr;

Camera::Camera(float startX, float startY) : x(startX), y(startY) { current = this; }

}  // namespace bat
