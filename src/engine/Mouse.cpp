#include "engine/Mouse.h"
#include <windows.h>
#include "engine/Camera.h"
#include "engine/Display.h"
#include "engine/Renderer.h"
#include "engine/TestHooks.h"

namespace bat {

Mouse* Mouse::current = nullptr;
MouseDispatcher* MouseDispatcher::current = nullptr;

namespace {
// 0x4ba330: the borders count
bool insideGamePicture(const Vec2& p) {
    const Display& display = Display::instance();
    return p.x >= 0.0f && p.x <= static_cast<float>(display.gameWidth) && p.y >= 0.0f &&
           p.y <= static_cast<float>(display.gameHeight);
}
}  // namespace

// 0x4cbd30
Mouse::Mouse() {
    current = this;
    cursor.mouseState = MouseState::Ignored;
    readPosition();
}

// 0x4cbdb0
Mouse::~Mouse() {
    showSystemCursor();
    current = nullptr;
}

// 0x4cbdf0
void Mouse::update() {
    readPosition();
    for (int i = 0; i < kButtons; ++i) {
        heldBefore[i] = held[i];
        held[i] = raw[i] || clicked[i];
        clicked[i] = false;
    }
}

bool Mouse::isDown(int button) const { return held[button]; }                                   // 0x4cbe30
bool Mouse::wasPressed(int button) const { return held[button] && !heldBefore[button]; }        // 0x4cbe40
bool Mouse::wasReleased(int button) const { return !held[button] && heldBefore[button]; }       // 0x4cbe70
bool Mouse::clickPending(int button) const { return clicked[button]; }                          // 0x4cc010

// 0x4cbea0
Vec2 Mouse::clientPosition() const {
    if (testhooks::ignoresFocus()) return client;
    POINT point;
    GetCursorPos(&point);
    ScreenToClient(Display::instance().window, &point);
    return Vec2{static_cast<float>(point.x), static_cast<float>(point.y)};
}

// 0x4cc030
void Mouse::readPosition() {
    if (testhooks::ignoresFocus()) {
        client = screen = position = Vec2{-1000.0f, -1000.0f};
        return;
    }
    POINT point;
    GetCursorPos(&point);
    screen = Vec2{static_cast<float>(point.x), static_cast<float>(point.y)};
    client = clientPosition();
    position = toGame(client);
}

// 0x4c7ce0
Vec2 Mouse::toGame(const Vec2& p) {
    const Display& display = Display::instance();
    Vec2 part;
    if (display.fullscreen) {
        const Rect area = Renderer::instance().outputRect();
        part.x = (p.x - area.x) / area.w;
        part.y = (p.y - area.y) / area.h;
    } else {
        part.x = p.x / static_cast<float>(display.outputWidth - 1);
        part.y = p.y / static_cast<float>(display.outputHeight - 1);
    }
    return Vec2{part.x * static_cast<float>(display.gameWidth), part.y * static_cast<float>(display.gameHeight)};
}

// 0x4c7d90
Vec2 Mouse::toWorld(const Vec2& game) {
    const Display& display = Display::instance();
    return Vec2{Camera::instance().x - display.halfGameWidth() + game.x,
                Camera::instance().y - display.halfGameHeight() + game.y};
}

// 0x4cbf10
void Mouse::updateCursor() {
    bool ownCursor = enabled && cursorVisible && cursor.image.texture;
    const Vec2 place = toGame(clientPosition());
    const bool inside = insideGamePicture(place);
    if (!inside) ownCursor = false;
    if (inside && (ownCursor || !enabled)) {
        if (systemCursorShown) {
            systemCursorShown = false;
            while (ShowCursor(FALSE) >= 0) {}
        }
    } else {
        showSystemCursor();
    }
    cursor.visible = ownCursor;
    if (ownCursor) {
        cursor.x = place.x;
        cursor.y = place.y;
    }
}

// 0x4cbfe0
void Mouse::showSystemCursor() {
    if (systemCursorShown) return;
    systemCursorShown = true;
    while (ShowCursor(TRUE) < 0) {}
}

void Mouse::buttonDown(int button) {
    if (!testhooks::ignoresFocus()) raw[button] = true;
}

void Mouse::buttonUp(int button, bool wasClick) {
    if (wasClick && !testhooks::ignoresFocus()) clicked[button] = true;
    raw[button] = false;
}

// --- MouseDispatcher ---

// 0x4c79e0
void MouseDispatcher::beforeDraw() {
    const Mouse& mouse = Mouse::instance();
    downBefore = down;
    down = mouse.isDown(0) || mouse.clickPending(0);
    const Vec2 game = Mouse::toGame(mouse.clientPosition());
    position = Mouse::toWorld(game);
    insidePicture = insideGamePicture(game);
    enabled = mouse.enabled;
}

// 0x4c7ab0
void MouseDispatcher::afterDraw() {
    auto leave = [](DisplayObject* object) {
        object->mouseState = MouseState::Idle;
        object->onMouseLeave();
        if (object->mouseListener) object->mouseListener->onMouseLeave(object);
    };
    auto enter = [](DisplayObject* object) {
        object->mouseState = MouseState::Hovered;
        object->onMouseEnter();
        if (object->mouseListener) object->mouseListener->onMouseEnter(object);
    };

    if (!pressed) {
        if (hovered != hoveredBefore) {
            if (hoveredBefore) leave(hoveredBefore);
            if (hovered) enter(hovered);
        }
        if (hovered && !downBefore && down) {
            pressed = hovered;
            pressed->press();
        }
    } else {
        // Between press and release only the pressed object hears about the mouse.
        if (hovered != hoveredBefore) {
            if (hoveredBefore == pressed) leave(pressed);
            else if (hovered == pressed) enter(pressed);
        }
        if (pressed && hovered == pressed && downBefore && !down) hovered->release();
        if (!down) {
            if (pressed && hovered != pressed) pressed->releaseOutside();
            forget();
            return;
        }
    }
    hoveredBefore = hovered;
    hovered = nullptr;
}

void MouseDispatcher::forget() { hovered = hoveredBefore = pressed = nullptr; }

void MouseDispatcher::forget(DisplayObject* object) {
    if (hovered == object) hovered = nullptr;
    if (hoveredBefore == object) hoveredBefore = nullptr;
    if (pressed == object) pressed = nullptr;
}

// 0x4c7bd0
void MouseDispatcher::enterScope() {
    ++DisplayObject::currentMouseScope;
    if (current) current->forget();
}

// 0x4c7bf0
void MouseDispatcher::leaveScope() {
    --DisplayObject::currentMouseScope;
    if (current) current->forget();
}

}  // namespace bat
