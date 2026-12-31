// AppState: a screen (loading, menu, level...).
#pragma once
#include <string>
#include "engine/AppStateEvent.h"
#include "engine/Entity.h"

namespace bat {

class IDestroyListener {                        // vtable 0x57905c
public:
    virtual ~IDestroyListener() {}
    virtual void onDestroyed() {}
};

class AppState : public AppStateEvent, public Entity, public IDestroyListener {
public:
    AppState(const std::wstring& stateName, DisplayObject* parentLayer);    // 0x4b79e0: shows itself in the layer
    ~AppState() override {}                     // 0x4b7ac0
    virtual void onEnter() {}                   // AppStateEvent slot 10: the fade from black has finished

    void step(float dt);                        // 0x4b7b30

    std::wstring stateName;                     // +0x174
    DisplayObject* layer;                       // +0x190
    bool runsDuringFade = true;                 // +0x194: also updated while the screen fades in
};

}  // namespace bat
