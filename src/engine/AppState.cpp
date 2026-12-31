#include "engine/AppState.h"

namespace bat {

// 0x4b79e0
AppState::AppState(const std::wstring& stateName, DisplayObject* parentLayer)
    : stateName(stateName), layer(parentLayer) {
    layer->addChild(&display);
}

// 0x4b7b30
void AppState::step(float dt) {
    update(dt);
    processEvents(dt);
    lateUpdate(dt);
    removeMarked();
}

}  // namespace bat
