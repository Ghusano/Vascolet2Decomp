// DisplayObject: node of the drawing tree. A node is drawn first, then its children in list order.
#pragma once
#include <list>
#include <string>
#include "engine/Types.h"

namespace bat {

class DisplayObject;

enum class BlendMode {      // values used at DisplayObject+0x34
    Additive0 = 0,
    Additive = 1,
    Silhouette = 2,         // shape of the picture filled with the object's colour
    Opaque = 3,
    Alpha = 4,
};

enum class ColorMode {      // DisplayObject+0x28
    Add = 0,                // picture + colour
    Multiply = 1,           // picture * colour
};

enum class MouseState { Idle = 0, Pressed = 1, Hovered = 2, Ignored = 3 };

// DisplayObject+0x88. Slots in the original's order.
class MouseListener {
public:
    virtual ~MouseListener() {}
    virtual void onMouseEnter(DisplayObject*) {}            // slot 1
    virtual void onMouseLeave(DisplayObject*) {}            // slot 2
    virtual void onMousePress(DisplayObject*) {}            // slot 3
    virtual void onMouseRelease(DisplayObject*) {}          // slot 4: released over the object (a click)
    virtual void onMouseReleaseOutside(DisplayObject*) {}   // slot 5
    virtual void onDragStart(DisplayObject*) {}             // slot 6
    virtual void onDragEnd(DisplayObject*) {}               // slot 7
};

// Vtable 0x5795c4, methods in its order.
class DisplayObject {
public:
    DisplayObject();                                        // 0x4c4120
    virtual ~DisplayObject();                               // 0x4c4220: leaves its parent, orphans its children
    // Draws only this node: `world` places it on screen, `parent` is the same for its parent node (nobody uses it).
    virtual void draw(const Transform& world, const Transform& parent, float alpha);    // slot 1
    virtual void onMouseEnter() {}                          // slot 2
    virtual void onMouseLeave() {}                          // slot 3
    virtual void onMousePress() {}                          // slot 4
    virtual void onMouseRelease() {}                        // slot 5
    virtual void onMouseReleaseOutside() {}                 // slot 6
    virtual void onUnused7() {}                             // slot 7: never called or overridden
    virtual void onMouseIgnored() {}                        // slot 8: the object stops reacting to the mouse
    virtual bool hitTest(const Transform& inverse, const Vec2& mouse);  // slot 9: false
    virtual void onOutOfScope() {}                          // slot 10: another screen or popup has the mouse
    virtual void drag(Transform& world) {}                  // slot 11: called while being dragged
    DisplayObject(const DisplayObject&) = delete;
    DisplayObject& operator=(const DisplayObject&) = delete;

    void addChild(DisplayObject* child);                    // 0x4c42b0: at the end; leaves its old parent first
    void removeFromParent();                                // 0x4c4340
    void removeChildren();                                  // 0x4c4380: only unlinks them
    void drawTree(const Transform& parent, const Transform& parentInverse, float alpha);    // 0x4c4430
    void sortChildrenByDepth();                             // 0x4c47e0: smaller first, equal ones keep their order

    void press();                                           // 0x4c45d0
    void release();                                         // 0x4c4620
    void releaseOutside();                                  // 0x4c4670
    void setMouseEnabled(bool enabled);                     // Idle or Ignored

    DisplayObject* parent() const { return parentNode; }
    const std::list<DisplayObject*>& children() const { return childNodes; }

    float x = 0.0f, y = 0.0f;                   // +0x04
    float scaleX = 1.0f, scaleY = 1.0f;         // +0x0c: 0 hides the object and its children
    float rotation = 0.0f;                      // +0x14: radians
    Color color;                                // +0x18: its alpha part is not used, see `alpha`
    ColorMode colorMode = ColorMode::Multiply;  // +0x28
    bool visible = true;                        // +0x2c
    float alpha = 1.0f;                         // +0x30: also applies to the children
    BlendMode blendMode = BlendMode::Alpha;     // +0x34
    MouseState mouseState = MouseState::Ignored;// +0x38
    int unknown3c = 1;                          // +0x3c: handed to the renderer, which ignores it
    std::wstring name;                          // +0x40
    float depth = 0.0f;                         // +0x84
    MouseListener* mouseListener = nullptr;     // +0x88
    int mouseScope;                             // +0x8c: value of currentMouseScope at creation
    bool smooth = true;                         // +0x90: linear filtering (false = sharp pixels)
    bool draggable = false;                     // +0x91
    bool dragging = false;                      // +0x92

    static int currentMouseScope;               // 0x5ac04c: only objects of this scope see the mouse

private:
    void checkMouse(const Transform& inverse);              // 0x4c46e0

    std::list<DisplayObject*> childNodes;                   // +0x5c
    DisplayObject* parentNode = nullptr;                    // +0x78
    std::list<DisplayObject*>::iterator placeInParent;      // +0x7c
};

}  // namespace bat
