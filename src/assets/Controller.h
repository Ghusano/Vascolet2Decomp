// Named buttons ("jump", "attack"...) on top of the keyboard.
#pragma once
#include <list>
#include <map>
#include <memory>
#include <string>
#include "engine/Keyboard.h"
#include "engine/Types.h"

struct ControllerConfig {
    bat::Key up = bat::Key::Up, down = bat::Key::Down, left = bat::Key::Left, right = bat::Key::Right;
    struct Binding { std::wstring button; bat::Key key; };
    std::list<Binding> bindings;                                // one button may have several keys
};

// Virtual methods are in vtable order (0x56ada4).
class VirtualController {
public:
    explicit VirtualController(const ControllerConfig& config);         // 0x418c20
    virtual ~VirtualController();                                       // 0x418e60
    virtual void update(float dt);                                      // 0x418ee0: reads the direction keys
    virtual bool isDown(const std::wstring& button) const;              // 0x4192a0: held
    virtual bool isPressed(const std::wstring& button) const;           // 0x419360: went down in this step
    virtual bool isMoving() const;                                      // 0x418fc0: enabled and direction is not zero
    virtual bool isAnyDown() const;                                     // 0x419010: moving, or any named button held
    virtual bool isEnabled() const;                                     // 0x419540: false while screens are changing

    // Length 0 or 1; x: -1 left, +1 right; y: -1 up, +1 down. Not cleared while disabled.
    bat::Vec2 direction;                                                // +0x04

private:
    const std::list<bat::Key>* keysOf(const std::wstring& button) const;  // 0x419420
    bat::Key up_, right_, down_, left_;                                 // +0x0c
    std::map<std::wstring, std::list<bat::Key>> buttons_;               // +0x1c
};

// Used for the "debug" controller of the released game: no button ever works (vtable 0x56adc4).
class VirtualControllerDecoy : public VirtualController {
public:
    using VirtualController::VirtualController;
    void update(float) override {}
    bool isDown(const std::wstring&) const override { return false; }
    bool isPressed(const std::wstring&) const override { return false; }
    bool isMoving() const override { return false; }
    bool isAnyDown() const override { return false; }
};

// Holds "menu", "debug" and "player" (vtable 0x569d98, global 0x5abf68).
class VirtualControllerManager {
public:
    VirtualControllerManager();
    ~VirtualControllerManager();
    static VirtualControllerManager& instance() { return *current_; }
    static bool exists() { return current_ != nullptr; }

    void createGameControllers(bool debugKeys = false);         // 0x464e90
    void update(float dt);                                      // 0x41a8d0
    VirtualController* controller(const std::wstring& name) const;      // nullptr if unknown

private:
    std::map<std::wstring, std::unique_ptr<VirtualController>> controllers_;
    static VirtualControllerManager* current_;
};

// The pair of controllers used by characters, the camera and the transition screen (0x46b300).
struct ControllerHelper {
    ControllerHelper(const std::wstring& mainName, const std::wstring& debugName);
    VirtualController* main = nullptr;                          // +0x00
    VirtualController* debug = nullptr;                         // +0x04
};
