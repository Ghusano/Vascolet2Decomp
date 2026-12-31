// Sound effects and music by name (vtable 0x56ad1c, global 0x5abf98).
#pragma once
#include <map>
#include <string>

namespace bat { class AudioBuffer; class Sound; }

class AudioLibrary {
public:
    AudioLibrary();                                             // 0x415440
    ~AudioLibrary();                                            // 0x415680
    static AudioLibrary& instance() { return *current_; }
    static bool exists() { return current_ != nullptr; }

    // The file is relative to assets/audio/fx/win/ or assets/audio/music/win/.
    void loadSound(const std::wstring& name, const std::wstring& file, float volume = 1.0f);   // 0x415770
    void loadMusic(const std::wstring& name, const std::wstring& file, float volume = 1.0f);   // 0x415a00
    void loadGameSounds();                                      // 0x4647c0: the 33 effects of the game

    // Restarts the effect if it is already playing. Unknown names only log a warning.
    void playSound(const std::wstring& name);                   // 0x415c70
    // An unknown name logs a warning and leaves the current music selected.
    void setMusic(const std::wstring& name);                    // 0x415570
    void playMusic(bool loop);                                  // 0x415d90: warning if none is selected
    void stopMusic();                                           // 0x415e10: warning if none is selected
    void unloadMusic();                                         // 0x415e90: stops and frees all music

    bool hasSound(const std::wstring& name) const { return sounds_.count(name) != 0; }
    bool hasMusic(const std::wstring& name) const { return music_.count(name) != 0; }
    const std::wstring& currentMusic() const { return currentMusic_; }

private:
    std::map<std::wstring, bat::AudioBuffer*> buffers_;         // +0x04: effects and music together
    std::map<std::wstring, bat::Sound*> sounds_;                // +0x2c
    std::map<std::wstring, bat::Sound*> music_;                 // +0x4c
    std::wstring currentMusic_;                                 // +0x6c
    static AudioLibrary* current_;
};
