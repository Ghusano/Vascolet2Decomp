// What the game does when the application starts, updates and ends (vtable 0x569c24).
#pragma once
#include "engine/AppStateEvent.h"

class Events : public bat::AppEvents {
public:
    void onStart() override;                                    // 0x401b50: creates the controllers
    void onExit() override;                                     // 0x401c70: frees all global objects
    void onUpdate(float dt) override;                           // 0x401db0: updates the controllers
    void onFullscreenChanged(bool fullscreen) override;         // 0x402080: keeps the options in step
};
