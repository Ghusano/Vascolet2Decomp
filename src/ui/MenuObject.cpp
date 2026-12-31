#include "ui/MenuObject.h"

#include <algorithm>
#include "engine/Keyboard.h"

namespace {
bool pressed(bat::Key key) { return bat::Keyboard::instance().wasPressed(key); }
}

// --- MenuButton ---

// 0x4b1fd0
void MenuButton::onAdded(bat::DisplayObject* parent) {
    parent->addChild(&sprite);
    setSelected(selected);
}

// 0x4b1ea0
void MenuButton::update(float dt) {
    MenuObject::update(dt);
    if (enabled && selected && onActivate && pressed(bat::Key::Enter)) onActivate();
}

// 0x4b59f0
void MenuButton::setSelected(bool on) {
    selected = on;
    if (const bat::Image* image = on ? overFrame : normalFrame) sprite.setImage(*image);
}

void MenuButton::setFrames(const bat::Image* normal, const bat::Image* over) {
    normalFrame = normal;
    overFrame = over;
}

// --- Checkbox ---

// 0x4aed30
void Checkbox::onAdded(bat::DisplayObject* parent) {
    parent->addChild(&sprite);
    refreshFrame();
}

// 0x4aebd0
void Checkbox::update(float dt) {
    MenuObject::update(dt);
    if (!enabled || !selected || !pressed(bat::Key::Enter)) return;
    checked = !checked;
    refreshFrame();
    if (onChange) onChange(checked);
}

// 0x4aed10
void Checkbox::setSelected(bool on) {
    selected = on;
    refreshFrame();
}

void Checkbox::setChecked(bool on) {
    checked = on;
    refreshFrame();
}

void Checkbox::setFrames(const bat::Image* off, const bat::Image* on, const bat::Image* offSelected,
                         const bat::Image* onSelected) {
    offFrame = off;
    onFrame = on;
    offSelectedFrame = offSelected;
    onSelectedFrame = onSelected;
}

// 0x4aed50
void Checkbox::refreshFrame() {
    if (!onFrame || !offFrame || !onSelectedFrame) return;
    const bat::Image* image = selected ? (checked ? onSelectedFrame : offSelectedFrame)
                                       : (checked ? onFrame : offFrame);
    if (image) sprite.setImage(*image);
}

// --- Slider ---

// 0x4b1fd0
void Slider::onAdded(bat::DisplayObject* parent) {
    parent->addChild(&sprite);
    setSelected(selected);
}

// 0x4b57f0
void Slider::update(float dt) {
    MenuObject::update(dt);
    if (!enabled || !selected) return;
    if (pressed(bat::Key::Right)) {
        setValue(value + 0.1f > 1.0f ? 1.0f : value + 0.1f);
    } else if (pressed(bat::Key::Left)) {
        setValue(std::max(0.0f, value - 0.1f));
    } else {
        return;
    }
    if (onChange) onChange(value);
}

// 0x4b59f0
void Slider::setSelected(bool on) {
    selected = on;
    if (const bat::Image* image = on ? overFrame : normalFrame) sprite.setImage(*image);
}

void Slider::setFrames(const bat::Image* normal, const bat::Image* over) {
    normalFrame = normal;
    overFrame = over;
}

void Slider::setTrack(float x, float y, float length) {
    trackX = x;
    trackY = y;
    trackLength = length;
}

// 0x4b5aa0
void Slider::setValue(float newValue) {
    value = newValue;
    sprite.x = value * trackLength + trackX;
    sprite.y = trackY;
}

// --- MenuObjectManager ---

// 0x4b2230
void MenuObjectManager::update(float dt) {
    bat::Entity::update(dt);
    if (!active || objects.empty()) return;

    size_t previous = selectedIndex;
    if (movesBack()) {
        selectedIndex = selectedIndex == 0 ? objects.size() - 1 : selectedIndex - 1;
    } else if (movesForward()) {
        selectedIndex = (selectedIndex + 1) % objects.size();
    }
    if (selectedIndex != previous) {
        objects[previous]->setSelected(false);
        objects[selectedIndex]->setSelected(true);
    }
}

// 0x4b23c0
bool MenuObjectManager::movesBack() const {
    MenuDirection way = objects[selectedIndex]->direction;
    if (way == MenuDirection::FromManager) way = direction;
    return pressed(way == MenuDirection::Vertical ? bat::Key::Up : bat::Key::Left);
}

// 0x4b2440
bool MenuObjectManager::movesForward() const {
    MenuDirection way = objects[selectedIndex]->direction;
    if (way == MenuDirection::FromManager) way = direction;
    return pressed(way == MenuDirection::Vertical ? bat::Key::Down : bat::Key::Right);
}

// 0x4b21b0
void MenuObjectManager::add(MenuObject* object) {
    objects.push_back(object);
    addChild(object);
    object->setSelected(false);
    objects.front()->setSelected(true);
}

// 0x4b2130
void MenuObjectManager::setActive(bool on) {
    active = on;
    for (MenuObject* object : objects) object->setEnabled(on);
}

// 0x4b2510
void MenuObjectManager::select(size_t index) {
    if (index == 0 || index >= objects.size()) return;
    objects[selectedIndex]->setSelected(false);
    selectedIndex = index;
    objects[selectedIndex]->setSelected(true);
}
