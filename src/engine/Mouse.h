// Mouse, and the object that tells display objects about it.
#pragma once
#include "engine/Sprite.h"
#include "engine/Types.h"

namespace bat {

class Mouse {
public:
    static constexpr int kButtons = 3;          // only button 0 (left) is ever filled in

    Mouse();                                    // 0x4cbd30, 0x4c7c10
    ~Mouse();                                   // 0x4cbdb0
    static Mouse& instance() { return *current; }
    static bool exists() { return current != nullptr; }

    void update();                              // 0x4cbdf0
    bool isDown(int button) const;              // 0x4cbe30
    bool wasPressed(int button) const;          // 0x4cbe40
    bool wasReleased(int button) const;         // 0x4cbe70
    Vec2 clientPosition() const;                // 0x4cbea0
    void updateCursor();                        // 0x4cbf10: own picture inside the game, system arrow outside
    void showSystemCursor();                    // 0x4cbfe0
    bool clickPending(int button) const;        // 0x4cc010

    static Vec2 toGame(const Vec2& client);     // 0x4c7ce0: window pixels -> 0..512, 0..384
    static Vec2 toWorld(const Vec2& game);      // 0x4c7d90: adds the camera

    void buttonDown(int button);                // from the window
    void buttonUp(int button, bool wasClick);

    Vec2 client;                                // +0x04
    Vec2 screen;                                // +0x0c
    Vec2 position;                              // +0x14: in the game's picture
    bool enabled = true;                        // +0x1c
    bool cursorVisible = true;                  // +0x1d
    Sprite cursor;                              // +0x20: set its image to replace the system arrow

private:
    void readPosition();                        // 0x4cc030
    bool raw[kButtons] = {};                    // +0xd8
    bool held[kButtons] = {};                   // +0xdb
    bool heldBefore[kButtons] = {};             // +0xde
    bool clicked[kButtons] = {};                // +0xe1: pressed and released between two updates
    bool systemCursorShown = true;              // +0xe4
    static Mouse* current;                      // 0x5ac0c8
};

// bat::DisplayObjectMouseManager. While a frame is drawn every object reports whether the mouse is over it; the last
// one (the topmost) wins, and gets its enter, leave, press and release calls after the frame.
class MouseDispatcher {
public:
    MouseDispatcher() { current = this; }
    ~MouseDispatcher() { current = nullptr; }
    static MouseDispatcher* instance() { return current; }      // may be null

    void beforeDraw();                          // 0x4c79e0
    void afterDraw();                           // 0x4c7ab0
    void forget();                              // no object is hovered or pressed any more
    void forget(DisplayObject* object);         // the object is being destroyed

    static void enterScope();                   // 0x4c7bd0
    static void leaveScope();                   // 0x4c7bf0

    DisplayObject* hovered = nullptr;           // +0x04: found in this frame
    DisplayObject* hoveredBefore = nullptr;     // +0x08
    DisplayObject* pressed = nullptr;           // +0x0c
    bool downBefore = false;                    // +0x10
    bool down = false;                          // +0x11
    Vec2 position;                              // +0x14: in the world
    bool insidePicture = false;                 // +0x1c
    bool enabled = true;                        // +0x1d

private:
    static MouseDispatcher* current;            // 0x5ac0c0
};

}  // namespace bat
