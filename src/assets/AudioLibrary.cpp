#include "assets/AudioLibrary.h"

#include "engine/Audio.h"
#include "engine/Log.h"

AudioLibrary* AudioLibrary::current_ = nullptr;

// 0x415440
AudioLibrary::AudioLibrary() { current_ = this; }

// 0x415680
AudioLibrary::~AudioLibrary() {
    unloadMusic();
    for (auto& entry : sounds_) bat::SoundManager::instance().destroy(entry.second);
    for (auto& entry : buffers_) delete entry.second;
    current_ = nullptr;
}

// 0x415770
void AudioLibrary::loadSound(const std::wstring& name, const std::wstring& file, float volume) {
    bat::AudioBufferDesc description;
    description.kind = bat::SoundKind::Effect;
    description.fileName = L"assets/audio/fx/win/" + file;
    description.volume = volume;
    bat::AudioBuffer* buffer = bat::Audio::instance().createBuffer(description);
    buffers_[name] = buffer;
    sounds_[name] = bat::Audio::instance().createSound(buffer);
}

// 0x415a00
void AudioLibrary::loadMusic(const std::wstring& name, const std::wstring& file, float volume) {
    bat::AudioBufferDesc description;
    description.kind = bat::SoundKind::Music;
    description.fileName = L"assets/audio/music/win/" + file;
    description.volume = volume;
    bat::AudioBuffer* buffer = bat::Audio::instance().createBuffer(description);
    buffers_[name] = buffer;
    music_[name] = bat::Audio::instance().createSound(buffer);
}

// 0x4647c0
void AudioLibrary::loadGameSounds() {
    // Volumes as the original really uses them: loading an effect resets the volume to 1 for the next line,
    // so lines without their own volume play at full volume.
    static const struct { const wchar_t* name; const wchar_t* file; float volume; } kSounds[] = {
        {L"boomerang", L"/boomerang.ogg", 0.7f},
        {L"boomerang2", L"/boomerang2.ogg", 1.0f},
        {L"boomerang3", L"/boomerang3.ogg", 1.0f},
        {L"jumpWater", L"/jumpWater.ogg", 1.0f},
        {L"jumpAir", L"/jumpAir.ogg", 0.4f},
        {L"coin", L"/coin.ogg", 0.75f},
        {L"coin2", L"/coin2.ogg", 0.75f},
        {L"coin3", L"/coin3.ogg", 0.75f},
        {L"coin4", L"/coin4.ogg", 0.75f},
        {L"energy", L"/energy.ogg", 0.4f},
        {L"extraLife", L"/extraLife.ogg", 1.0f},
        {L"fall1", L"/fall1.ogg", 0.5f},
        {L"fall2", L"/fall2.ogg", 0.5f},
        {L"fall3", L"/fall3.ogg", 0.5f},
        {L"footStep1", L"/footStep1.ogg", 0.1f},
        {L"footStep2", L"/footStep2.ogg", 0.1f},
        {L"vascolet", L"/vascolet.ogg", 1.0f},
        {L"wings", L"/wings.ogg", 1.0f},
        {L"door", L"/door.ogg", 1.0f},
        {L"key", L"/key.ogg", 1.0f},
        {L"willyFire", L"/willyFire.ogg", 1.0f},
        {L"v_explosion", L"/v_explosion.ogg", 1.0f},
        {L"v_death1", L"/v_death1.ogg", 0.25f},
        {L"v_death2", L"/vasco_death.ogg", 1.0f},
        {L"cs_3B", L"cs_3B.ogg", 1.0f},
        {L"double_jump", L"/double_jump.ogg", 0.8f},
        {L"boss_death", L"/boss_death.ogg", 1.0f},
        {L"swim", L"/swim.ogg", 1.0f},
        {L"boomerang_wall_hit", L"/boomerang_wall_hit.ogg", 0.5f},
        {L"save", L"/save.ogg", 1.0f},
        {L"help", L"/help.ogg", 1.0f},
        {L"enemy_boomerang_hit", L"/enemy_boomerang_hit.ogg", 0.5f},
        {L"enemy_hit", L"/enemy_hit.ogg", 1.0f},
    };
    for (const auto& sound : kSounds) loadSound(sound.name, sound.file, sound.volume);
}

// 0x415c70
void AudioLibrary::playSound(const std::wstring& name) {
    const auto found = sounds_.find(name);
    if (found == sounds_.end()) {
        bat::logWarning(L"Warning!! The Sound that you try to play: " + name + L" is not loaded.");
        return;
    }
    found->second->stop();
    found->second->play(false);
}

// 0x415570
void AudioLibrary::setMusic(const std::wstring& name) {
    if (music_.count(name) == 0) {
        bat::logWarning(L"Warning!! The music " + name + L" is not loaded.");
        return;
    }
    currentMusic_ = name;
}

// 0x415d90
void AudioLibrary::playMusic(bool loop) {
    if (currentMusic_.empty()) {
        bat::logWarning(L"Warning!! The current music is not set");
        return;
    }
    music_[currentMusic_]->play(loop);
}

// 0x415e10
void AudioLibrary::stopMusic() {
    if (currentMusic_.empty()) {
        bat::logWarning(L"Warning!! The current music is not set");
        return;
    }
    music_[currentMusic_]->stop();
}

// 0x415e90
void AudioLibrary::unloadMusic() {
    for (auto& entry : music_) {
        entry.second->stop();
        bat::SoundManager::instance().destroy(entry.second);
        const auto buffer = buffers_.find(entry.first);
        if (buffer != buffers_.end()) {
            delete buffer->second;
            buffers_.erase(buffer);
        }
    }
    music_.clear();
    currentMusic_.clear();
}
