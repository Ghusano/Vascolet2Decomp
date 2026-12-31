// GameOptions: the settings of the options menu, stored in the save file.
#pragma once

class GameOptions {
public:
    GameOptions();                          // inlined in 0x480c60
    ~GameOptions();                         // 0x402940
    static GameOptions& instance() { return *current; }
    static bool exists() { return current != nullptr; }

    // Each setter also applies the setting at once.
    void setMusicVolume(float volume);      // 0x402880
    void setEffectsVolume(float volume);    // 0x402840
    void setMusicOn(bool on);               // 0x402900
    void setEffectsOn(bool on);             // 0x4028c0
    void setFullscreen(bool on);            // 0x402080 (also what Alt+Enter calls)
    void setStretchScreen(bool on);

    float musicVolume = 0.5f;               // +0x04 (0..1)
    float effectsVolume = 0.5f;             // +0x08 (0..1)
    bool musicOn = true;                    // +0x0c
    bool effectsOn = true;                  // +0x0d
    bool fullscreen = false;                // +0x0e
    bool stretchScreen = false;             // +0x0f: fill the whole window instead of keeping the 4:3 shape

private:
    static GameOptions* current;            // 0x5abfa0
};
