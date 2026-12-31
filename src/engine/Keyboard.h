// Keyboard (DirectInput 8), and the buffer of typed characters.
#pragma once
#include <list>

struct IDirectInput8W;
struct IDirectInputDevice8W;

namespace bat {

// The original's own key numbers (table at 0x4cbb90): the DirectInput codes with the gaps removed.
enum class Key : int {
    Escape = 0, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9, Num0, Minus, Equals, Backspace, Tab,
    Q = 15, W, E, R, T, Y, U, I, O, P, LeftBracket, RightBracket, Enter, LeftControl,
    A = 29, S, D, F, G, H, J, K, L, Semicolon, Apostrophe, Grave, LeftShift, Backslash,
    Z = 43, X, C, V, B, N, M, Comma, Period, Slash, RightShift, NumpadMultiply, LeftAlt, Space, CapsLock,
    F1 = 58, F2, F3, F4, F5, F6, F7, F8, F9, F10, NumLock, ScrollLock,
    Numpad7 = 70, Numpad8, Numpad9, NumpadSubtract, Numpad4, Numpad5, Numpad6, NumpadAdd,
    Numpad1 = 78, Numpad2, Numpad3, Numpad0, NumpadDecimal,
    Oem102 = 83, F11, F12, F13, F14, F15, Kana, AbntC1, Convert, NoConvert, Yen, AbntC2, NumpadEquals,
    PreviousTrack = 96, At, Colon, Underline, Kanji, Stop, Ax, Unlabeled, NextTrack, NumpadEnter, RightControl,
    Mute = 107, Calculator, PlayPause, MediaStop, VolumeDown, VolumeUp, WebHome, NumpadComma, NumpadDivide, SysRq,
    RightAlt = 117, Pause, Home, Up, PageUp, Left, Right, End, Down, PageDown, Insert, Delete,
    LeftWindows = 129, RightWindows, Menu, Power, Sleep, Wake, WebSearch, WebFavorites, WebRefresh, WebStop,
    WebForward = 139, WebBack, MyComputer, Mail, MediaSelect,
    Count = 144
};

class Keyboard {
public:
    Keyboard();                                 // 0x4cb800
    ~Keyboard();                                // 0x4cb8f0
    static Keyboard& instance() { return *current; }
    static bool exists() { return current != nullptr; }

    // 0x4cba00: reads the keys. The App calls it once per step; an extra call makes every wasPressed() false for
    // keys that are already down, which some menus use to "swallow" a key.
    void update();
    bool isDown(Key key) const;                 // 0x4cbac0
    bool wasPressed(Key key) const;             // 0x4cbae0: down now, not at the last update
    bool wasReleased(Key key) const;            // 0x4cbb10
    bool anyDown() const { return anyKey; }                             // 0x4cbb40
    bool anyPressed() const { return anyKey && !anyKeyBefore; }         // 0x4cbb50
    bool allReleased() const { return !anyKey && anyKeyBefore; }        // 0x4cbb70

    static unsigned char scanCode(Key key);     // DirectInput code of a key
    static bool keyFromName(const char* name, Key& key);    // rebuild only, for scripted input

private:
    bool createDevice();                        // 0x4cb980
    IDirectInput8W* input = nullptr;            // +0x0c
    IDirectInputDevice8W* device = nullptr;     // +0x10
    unsigned char keys[256] = {};               // +0xa4
    unsigned char keysBefore[256] = {};         // +0x1a4
    bool anyKey = false;                        // +0x2a4
    bool anyKeyBefore = false;                  // +0x2a5
    bool canToggleFullscreen = true;            // +0x2a6: Alt+Enter was released since the last toggle
    static Keyboard* current;                   // 0x5abfa8
};

// 0x4c8080. Switched off and unused in the released game.
class KeyPressBuffer {
public:
    explicit KeyPressBuffer(unsigned capacity) : capacity(capacity) { current = this; }
    ~KeyPressBuffer() { current = nullptr; }
    static KeyPressBuffer* instance() { return current; }
    void push(wchar_t c) { if (characters.size() < capacity) characters.push_back(c); }     // 0x4c8170

    unsigned capacity;                          // +0x04
    std::list<wchar_t> characters;              // +0x08
    bool enabled = false;                       // +0x24

private:
    static KeyPressBuffer* current;             // 0x5ac0c4
};

}  // namespace bat
