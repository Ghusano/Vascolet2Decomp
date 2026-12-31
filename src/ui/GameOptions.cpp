#include "ui/GameOptions.h"

#include "engine/Audio.h"
#include "engine/Display.h"
#include "engine/Renderer.h"

GameOptions* GameOptions::current = nullptr;

namespace {

void applyMusicVolume(float volume) {
    bat::Audio::instance().musicVolume = volume;
    bat::SoundManager::instance().updateVolumes();
}

void applyEffectsVolume(float volume) {
    bat::Audio::instance().effectsVolume = volume;
    bat::SoundManager::instance().updateVolumes();
}

}  // namespace

GameOptions::GameOptions() { current = this; }

// 0x402940
GameOptions::~GameOptions() { current = nullptr; }

// 0x402880
void GameOptions::setMusicVolume(float volume) {
    musicVolume = volume;
    applyMusicVolume(musicOn ? volume : 0.0f);
}

// 0x402840
void GameOptions::setEffectsVolume(float volume) {
    effectsVolume = volume;
    applyEffectsVolume(effectsOn ? volume : 0.0f);
}

// 0x402900
void GameOptions::setMusicOn(bool on) {
    musicOn = on;
    applyMusicVolume(on ? musicVolume : 0.0f);
}

// 0x4028c0
void GameOptions::setEffectsOn(bool on) {
    effectsOn = on;
    applyEffectsVolume(on ? effectsVolume : 0.0f);
}

void GameOptions::setFullscreen(bool on) {
    fullscreen = on;
    bat::Display& window = bat::Display::instance();
    if (window.fullscreen != on) window.toggleFullscreen();
}

void GameOptions::setStretchScreen(bool on) {
    stretchScreen = on;
    bat::Renderer::instance().keepAspect = !on;
}
