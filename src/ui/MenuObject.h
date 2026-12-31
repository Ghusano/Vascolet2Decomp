// Menu widgets and the manager that moves the selection between them with the keyboard.
#pragma once
#include <functional>
#include <vector>
#include "engine/Entity.h"
#include "engine/ImageMap.h"
#include "engine/Sprite.h"

// Which pair of arrow keys leaves this widget.
enum class MenuDirection { Vertical = 0, Horizontal = 1, FromManager = 2 };

class MenuObject : public bat::Entity {
public:
    virtual void setSelected(bool on) { selected = on; }   // 0x4aeb80
    virtual void setEnabled(bool on) { enabled = on; }     // 0x4aeb90

    bool selected = false;                                  // +0x16c
    bool enabled = true;                                    // +0x16d
    MenuDirection direction = MenuDirection::FromManager;   // +0x170
};

// A picture that changes when selected; Enter activates it.
class MenuButton : public MenuObject {
public:
    void onAdded(bat::DisplayObject* parent) override;      // 0x4b1fd0
    void update(float dt) override;                         // 0x4b1ea0
    void reset() override {}
    void setSelected(bool on) override;                     // 0x4b59f0
    void setFrames(const bat::Image* normal, const bat::Image* over);

    const bat::Image* overFrame = nullptr;            // +0x174
    const bat::Image* normalFrame = nullptr;          // +0x178
    bat::Sprite sprite;                                     // +0x17c
    std::function<void()> onActivate;                       // +0x234 (a listener object in the original)
};

// An on/off switch; Enter flips it.
class Checkbox : public MenuObject {
public:
    void onAdded(bat::DisplayObject* parent) override;      // 0x4aed30
    void update(float dt) override;                         // 0x4aebd0
    void reset() override {}
    void setSelected(bool on) override;                     // 0x4aed10
    void setChecked(bool on);
    void setFrames(const bat::Image* off, const bat::Image* on,
                   const bat::Image* offSelected, const bat::Image* onSelected);

    const bat::Image* onSelectedFrame = nullptr;      // +0x174
    const bat::Image* offSelectedFrame = nullptr;     // +0x178
    const bat::Image* onFrame = nullptr;              // +0x17c
    const bat::Image* offFrame = nullptr;             // +0x180
    bat::Sprite sprite;                                     // +0x184
    std::function<void(bool)> onChange;                     // +0x23c
    bool checked = false;                                   // +0x240

private:
    void refreshFrame();                                    // 0x4aed50
};

// A knob on a horizontal track; Left and Right move it one tenth.
class Slider : public MenuObject {
public:
    void onAdded(bat::DisplayObject* parent) override;      // 0x4b1fd0
    void update(float dt) override;                         // 0x4b57f0
    void reset() override {}
    void setSelected(bool on) override;                     // 0x4b59f0
    void setFrames(const bat::Image* normal, const bat::Image* over);
    void setTrack(float x, float y, float length);
    void setValue(float newValue);                          // 0x4b5aa0

    const bat::Image* overFrame = nullptr;            // +0x174
    const bat::Image* normalFrame = nullptr;          // +0x178
    bat::Sprite sprite;                                     // +0x17c
    std::function<void(float)> onChange;                    // +0x234
    float trackX = 0.0f, trackY = 0.0f;                     // +0x238
    float trackLength = 0.0f;                               // +0x240
    float value = 0.0f;                                     // +0x244 (0..1)
};

class MenuObjectManager : public bat::Entity {
public:
    void update(float dt) override;                         // 0x4b2230
    void add(MenuObject* object);                           // 0x4b21b0: takes ownership; the first one is selected
    void setActive(bool on);                                // 0x4b2130
    void select(size_t index);                              // 0x4b2510: ignores 0 and numbers out of range

    MenuDirection direction = MenuDirection::Vertical;      // +0x18c

private:
    bool movesBack() const;                                 // 0x4b23c0
    bool movesForward() const;                              // 0x4b2440

    std::vector<MenuObject*> objects;                       // +0x16c
    size_t selectedIndex = 0;                               // +0x184
    bool active = true;                                     // +0x188
};
