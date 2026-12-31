#include "engine/DisplayObject.h"
#include "engine/MathUtil.h"
#include "engine/Mouse.h"

namespace bat {

int DisplayObject::currentMouseScope = 0;

// 0x4c4120
DisplayObject::DisplayObject() : mouseScope(currentMouseScope) {}

// 0x4c4220
DisplayObject::~DisplayObject() {
    if (MouseDispatcher* dispatcher = MouseDispatcher::instance()) dispatcher->forget(this);
    removeChildren();
    removeFromParent();
}

// 0x4c42b0
void DisplayObject::addChild(DisplayObject* child) {
    child->removeFromParent();
    child->parentNode = this;
    child->placeInParent = childNodes.insert(childNodes.end(), child);
}

// 0x4c4340
void DisplayObject::removeFromParent() {
    if (!parentNode) return;
    parentNode->childNodes.erase(placeInParent);
    parentNode = nullptr;
}

// 0x4c4380
void DisplayObject::removeChildren() {
    for (DisplayObject* child : childNodes) child->parentNode = nullptr;
    childNodes.clear();
}

void DisplayObject::draw(const Transform&, const Transform&, float) {}

bool DisplayObject::hitTest(const Transform&, const Vec2&) { return false; }

// 0x4c4430
void DisplayObject::drawTree(const Transform& parent, const Transform& parentInverse, float parentAlpha) {
    if (!visible || !(alpha > 0.0f) || scaleX == 0.0f || scaleY == 0.0f) return;

    Transform world = math::combine(parent, math::makeTransform(Vec2{scaleX, scaleY}, rotation, Vec2{x, y}));
    const float totalAlpha = parentAlpha * alpha;
    if (dragging) drag(world);

    Transform local;
    local.a = 1.0f; local.b = 0.0f; local.c = 0.0f; local.d = 1.0f;
    local.tx = -x;
    local.ty = -y;
    math::rotate(local, -rotation);
    math::scale(local, 1.0f / scaleX, 1.0f / scaleY);
    const Transform inverse = math::combine(local, parentInverse);

    if (mouseState != MouseState::Ignored) checkMouse(inverse);
    draw(world, parent, totalAlpha);
    for (DisplayObject* child : childNodes) child->drawTree(world, inverse, totalAlpha);
}

// 0x4c46e0
void DisplayObject::checkMouse(const Transform& inverse) {
    if (mouseScope != currentMouseScope) {
        mouseState = MouseState::Idle;
        onOutOfScope();
        return;
    }
    MouseDispatcher* dispatcher = MouseDispatcher::instance();
    if (dispatcher->enabled && dispatcher->insidePicture && hitTest(inverse, dispatcher->position))
        dispatcher->hovered = this;
}

// 0x4c47e0
void DisplayObject::sortChildrenByDepth() {
    childNodes.sort([](const DisplayObject* a, const DisplayObject* b) { return a->depth < b->depth; });
}

// 0x4c45d0
void DisplayObject::press() {
    mouseState = MouseState::Pressed;
    onMousePress();
    if (mouseListener) mouseListener->onMousePress(this);
    if (draggable) {
        dragging = true;
        if (mouseListener) mouseListener->onDragStart(this);
    }
}

// 0x4c4620
void DisplayObject::release() {
    mouseState = MouseState::Idle;
    onMouseRelease();
    if (mouseListener) mouseListener->onMouseRelease(this);
    if (dragging) {
        dragging = false;
        if (mouseListener) mouseListener->onDragEnd(this);
    }
}

// 0x4c4670
void DisplayObject::releaseOutside() {
    mouseState = MouseState::Idle;
    onMouseReleaseOutside();
    if (mouseListener) mouseListener->onMouseReleaseOutside(this);
    if (dragging) {
        dragging = false;
        if (mouseListener) mouseListener->onDragEnd(this);
    }
}

void DisplayObject::setMouseEnabled(bool enabled) {
    if (enabled) {
        if (mouseState == MouseState::Ignored) mouseState = MouseState::Idle;
    } else if (mouseState != MouseState::Ignored) {
        mouseState = MouseState::Ignored;
        onMouseIgnored();
    }
}

}  // namespace bat
