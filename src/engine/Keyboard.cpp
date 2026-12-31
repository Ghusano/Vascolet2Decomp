#define DIRECTINPUT_VERSION 0x0800
#include "engine/Keyboard.h"
#include <cstring>
#include <windows.h>
#include <dinput.h>
#include "engine/Display.h"
#include "engine/Log.h"
#include "engine/TestHooks.h"

namespace bat {

namespace {

constexpr int kKeyCount = static_cast<int>(Key::Count);

// 0x4cbb90, from key 83 on; before that the code is the key number + 1
const unsigned char kHighScanCodes[kKeyCount - 83] = {
    0x56, 0x57, 0x58, 0x64, 0x65, 0x66, 0x70, 0x73, 0x79, 0x7b, 0x7d, 0x7e, 0x8d, 0x90, 0x91, 0x92,
    0x93, 0x94, 0x95, 0x96, 0x97, 0x99, 0x9c, 0x9d, 0xa0, 0xa1, 0xa2, 0xa4, 0xae, 0xb0, 0xb2, 0xb3,
    0xb5, 0xb7, 0xb8, 0xc5, 0xc7, 0xc8, 0xc9, 0xcb, 0xcd, 0xcf, 0xd0, 0xd1, 0xd2, 0xd3, 0xdb, 0xdc,
    0xdd, 0xde, 0xdf, 0xe3, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xeb, 0xec, 0xed};

const struct { const char* name; Key key; } kKeyNames[] = {
    {"Escape", Key::Escape}, {"Enter", Key::Enter}, {"Space", Key::Space}, {"Tab", Key::Tab},
    {"Backspace", Key::Backspace}, {"Up", Key::Up}, {"Down", Key::Down}, {"Left", Key::Left}, {"Right", Key::Right},
    {"Home", Key::Home}, {"End", Key::End}, {"PageUp", Key::PageUp}, {"PageDown", Key::PageDown},
    {"Insert", Key::Insert}, {"Delete", Key::Delete}, {"LeftShift", Key::LeftShift}, {"RightShift", Key::RightShift},
    {"LeftControl", Key::LeftControl}, {"RightControl", Key::RightControl}, {"LeftAlt", Key::LeftAlt},
    {"RightAlt", Key::RightAlt}, {"Num1", Key::Num1}, {"Num2", Key::Num2}, {"Num3", Key::Num3}, {"Num4", Key::Num4},
    {"Num5", Key::Num5}, {"Num6", Key::Num6}, {"Num7", Key::Num7}, {"Num8", Key::Num8}, {"Num9", Key::Num9},
    {"Num0", Key::Num0}, {"A", Key::A}, {"B", Key::B}, {"C", Key::C}, {"D", Key::D}, {"E", Key::E}, {"F", Key::F},
    {"G", Key::G}, {"H", Key::H}, {"I", Key::I}, {"J", Key::J}, {"K", Key::K}, {"L", Key::L}, {"M", Key::M},
    {"N", Key::N}, {"O", Key::O}, {"P", Key::P}, {"Q", Key::Q}, {"R", Key::R}, {"S", Key::S}, {"T", Key::T},
    {"U", Key::U}, {"V", Key::V}, {"W", Key::W}, {"X", Key::X}, {"Y", Key::Y}, {"Z", Key::Z}};

}  // namespace

Keyboard* Keyboard::current = nullptr;
KeyPressBuffer* KeyPressBuffer::current = nullptr;

// 0x4cb800
Keyboard::Keyboard() {
    current = this;
    if (!createDevice()) logWarning(L"The keyboard could not be opened");
}

// 0x4cb8f0
Keyboard::~Keyboard() {
    if (device) {
        device->Unacquire();
        device->Release();
    }
    if (input) input->Release();
    current = nullptr;
}

// 0x4cb980
bool Keyboard::createDevice() {
    if (FAILED(DirectInput8Create(GetModuleHandleW(nullptr), DIRECTINPUT_VERSION, IID_IDirectInput8W,
                                  reinterpret_cast<void**>(&input), nullptr)))
        return false;
    if (FAILED(input->CreateDevice(GUID_SysKeyboard, &device, nullptr))) return false;
    if (FAILED(device->SetDataFormat(&c_dfDIKeyboard))) return false;
    return SUCCEEDED(device->SetCooperativeLevel(Display::instance().window, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND));
}

unsigned char Keyboard::scanCode(Key key) {
    const int index = static_cast<int>(key);
    return index < 83 ? static_cast<unsigned char>(index + 1) : kHighScanCodes[index - 83];
}

bool Keyboard::keyFromName(const char* name, Key& key) {
    for (const auto& entry : kKeyNames) {
        if (_stricmp(entry.name, name) == 0) {
            key = entry.key;
            return true;
        }
    }
    return false;
}

// 0x4cba00
void Keyboard::update() {
    if (device && !testhooks::scriptsKeyboard()) device->Acquire();
    std::memcpy(keysBefore, keys, sizeof keys);
    if (testhooks::scriptsKeyboard()) testhooks::applyKeys(keys);
    else if (device) device->GetDeviceState(sizeof keys, keys);
    anyKeyBefore = anyKey;
    anyKey = false;
    for (unsigned char state : keys) {
        if (state & 0x80) {
            anyKey = true;
            break;
        }
    }

    if (!isDown(Key::LeftAlt) || !isDown(Key::Enter)) {
        canToggleFullscreen = true;
        return;
    }
    if (canToggleFullscreen) {
        canToggleFullscreen = false;
        Display::instance().toggleFullscreen();
    }
    keys[scanCode(Key::Enter)] = 0;     // the game must not see this Enter
}

// 0x4cbac0
bool Keyboard::isDown(Key key) const { return (keys[scanCode(key)] & 0x80) != 0; }

// 0x4cbae0
bool Keyboard::wasPressed(Key key) const { return isDown(key) && (keysBefore[scanCode(key)] & 0x80) == 0; }

// 0x4cbb10
bool Keyboard::wasReleased(Key key) const { return !isDown(key) && (keysBefore[scanCode(key)] & 0x80) != 0; }

}  // namespace bat
