#include "assets/Controller.h"

#include "engine/App.h"
#include "engine/Log.h"
#include "engine/MathUtil.h"

// 0x418c20
VirtualController::VirtualController(const ControllerConfig& config)
    : up_(config.up), right_(config.right), down_(config.down), left_(config.left) {
    for (const ControllerConfig::Binding& binding : config.bindings) buttons_[binding.button].push_back(binding.key);
}

VirtualController::~VirtualController() = default;

// 0x418ee0
void VirtualController::update(float) {
    const bat::Keyboard& keyboard = bat::Keyboard::instance();
    float x = 0.0f, y = 0.0f;
    if (keyboard.isDown(up_)) y = -1.0f;
    if (keyboard.isDown(down_)) y += 1.0f;
    if (keyboard.isDown(right_)) x = 1.0f;
    if (keyboard.isDown(left_)) x -= 1.0f;
    direction.x = x;
    direction.y = y;
    const float squaredLength = x * x + y * y;
    if (squaredLength > 0.0f) bat::math::normalize(direction);
}

// 0x419420
const std::list<bat::Key>* VirtualController::keysOf(const std::wstring& button) const {
    const auto found = buttons_.find(button);
    if (found == buttons_.end()) {
        bat::logWarning(L"Key not found " + button);
        return nullptr;     // the original goes on with an invalid iterator here
    }
    return &found->second;
}

// 0x4192a0
bool VirtualController::isDown(const std::wstring& button) const {
    if (!isEnabled()) return false;
    if (const std::list<bat::Key>* keys = keysOf(button))
        for (bat::Key key : *keys)
            if (bat::Keyboard::instance().isDown(key)) return true;
    return false;
}

// 0x419360
bool VirtualController::isPressed(const std::wstring& button) const {
    if (!isEnabled()) return false;
    if (const std::list<bat::Key>* keys = keysOf(button))
        for (bat::Key key : *keys)
            if (bat::Keyboard::instance().wasPressed(key)) return true;
    return false;
}

// 0x418fc0
bool VirtualController::isMoving() const {
    if (!isEnabled()) return false;
    return direction.x * direction.x + direction.y * direction.y != 0.0f;
}

// 0x419010
bool VirtualController::isAnyDown() const {
    if (isMoving()) return true;
    if (!isEnabled()) return false;
    for (const auto& button : buttons_)
        for (bat::Key key : button.second)
            if (bat::Keyboard::instance().isDown(key)) return true;
    return false;
}

// 0x419540
bool VirtualController::isEnabled() const { return bat::App::instance().transition() == 0.0f; }

VirtualControllerManager* VirtualControllerManager::current_ = nullptr;

VirtualControllerManager::VirtualControllerManager() { current_ = this; }
VirtualControllerManager::~VirtualControllerManager() { current_ = nullptr; }

// 0x464e90
void VirtualControllerManager::createGameControllers(bool debugKeys) {
    using bat::Key;
    // The four directions are also named buttons in every controller.
    const std::list<ControllerConfig::Binding> directions = {
        {L"up", Key::Up}, {L"down", Key::Down}, {L"left", Key::Left}, {L"right", Key::Right}};

    ControllerConfig menu;
    menu.bindings = directions;
    menu.bindings.insert(menu.bindings.end(), {{L"accept", Key::Enter}, {L"cancel", Key::Escape}, {L"accept", Key::Z}});
    controllers_[L"menu"] = std::make_unique<VirtualController>(menu);

    ControllerConfig debug;
    debug.bindings = directions;
    debug.bindings.insert(debug.bindings.end(),
        {{L"1", Key::Num1}, {L"2", Key::Num2}, {L"3", Key::Num3}, {L"action", Key::Enter}, {L"prev", Key::N},
         {L"next", Key::M}, {L"toggle", Key::T}, {L"console:toggle", Key::Num0}, {L"console:erase", Key::End},
         {L"toggle_tile_lines", Key::L}, {L"toggle_char_lines", Key::K}, {L"add_cereals", Key::C},
         {L"add_itemVascolet", Key::V}});
    if (debugKeys)
        controllers_[L"debug"] = std::make_unique<VirtualController>(debug);
    else
        controllers_[L"debug"] = std::make_unique<VirtualControllerDecoy>(debug);

    ControllerConfig player;
    player.bindings = directions;
    player.bindings.insert(player.bindings.end(),
        {{L"attack", Key::A}, {L"jump", Key::S}, {L"attack", Key::X}, {L"jump", Key::Z}, {L"accept", Key::Enter},
         {L"cancel", Key::Escape}, {L"accept", Key::Z}, {L"accept", Key::S}});
    controllers_[L"player"] = std::make_unique<VirtualController>(player);
}

// 0x41a8d0
void VirtualControllerManager::update(float dt) {
    for (auto& entry : controllers_) entry.second->update(dt);
}

VirtualController* VirtualControllerManager::controller(const std::wstring& name) const {
    const auto found = controllers_.find(name);
    return found == controllers_.end() ? nullptr : found->second.get();
}

// 0x46b300
ControllerHelper::ControllerHelper(const std::wstring& mainName, const std::wstring& debugName)
    : main(VirtualControllerManager::instance().controller(mainName)),
      debug(VirtualControllerManager::instance().controller(debugName)) {}
