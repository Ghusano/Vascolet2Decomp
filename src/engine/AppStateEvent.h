// Notifications that the window and the main loop send to screens and to the game's global object.
#pragma once

namespace bat {

class DisplayObject;

class AppStateEvent {                           // vtable 0x569c6c, methods in its order
public:
    virtual ~AppStateEvent() {}
    virtual void onPopupOpened() {}             // slot 1: a popup screen covers this one
    virtual void onPopupClosed() {}             // slot 2
    virtual bool onDeviceLost() { return true; }    // slot 3
    virtual bool onDeviceReset() { return true; }   // slot 4
    // `layer` is a node that is only drawn while the program is paused, for a "paused" picture. Nobody uses it.
    virtual void onPause(DisplayObject* layer) {}       // slot 5: the window is being moved or lost the focus
    virtual void onUnpause() {}                         // slot 6
    virtual void onMinimize(DisplayObject* layer) {}    // slot 7
    virtual void onRestore() {}                         // slot 8
    virtual void onFullscreenChanged(bool fullscreen) {}    // slot 9
};

// The game's global object: AppSettings::events (the original's class is called Events, 0x569c24).
class AppEvents : public AppStateEvent {
public:
    virtual void onStart() {}                   // slot 10: before the first screen is created
    virtual void onExit() {}                    // slot 11: after the last screen is gone
    virtual void onUpdate(float dt) {}          // slot 12: start of every step, after reading the input
    virtual void onAfterUpdate(float dt) {}     // slot 13: end of every step
    virtual void onBeforeDraw() {}              // slot 14
    virtual void onDraw() {}                    // slot 15: after the picture is shown
};

}  // namespace bat
