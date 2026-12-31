// Sound: OpenAL for playing, libvorbisfile (the game's own DLL, loaded from its folder) for reading .ogg files.
#pragma once
#include <list>
#include <string>
#include <vector>

namespace bat {

enum class SoundKind { Effect = 0, Music = 1 };

struct AudioBufferDesc {                        // 0x416320
    SoundKind kind = SoundKind::Effect;         // +0x08
    std::wstring fileName;                      // +0x0c
    float volume = 1.0f;                        // +0x28
    bool loadNow = true;                        // +0x2c: false = at the first play
    int sampleSize = 1;                         // +0x30: 1 = 16 bits, otherwise 8 bits
    bool signedSamples = true;                  // +0x34
};

// A decoded .ogg file (0x4cf920). Music is decoded completely too: the original does not stream.
class AudioBuffer {
public:
    explicit AudioBuffer(const AudioBufferDesc& desc);
    ~AudioBuffer();                             // 0x4cf9a0
    bool load();                                // 0x4cfa00: false if it was loaded already

    AudioBufferDesc desc;                       // +0x04, +0x08, +0x24..+0x30
    bool loaded = false;                        // +0x31
    unsigned handle = 0;                        // +0x34
};

// Something that can be played (0x4cc370). Methods in vtable order (0x579c60).
class Sound {
public:
    enum State { Created = 0, Playing = 1, Paused = 2, Stopped = 3 };

    explicit Sound(AudioBuffer* buffer) : buffer(buffer) {}
    ~Sound();                                   // 0x4cfa90
    void play(bool loop);                       // 0x4cfad0: nothing happens if all channels are busy
    void pause();                               // 0x4cfbf0
    void stop();                                // 0x4cfc20: also gives its channel back
    void suspend();                             // 0x4cfc90: pauses it if it is playing
    void resume();                              // 0x4cfcb0: undoes suspend()
    void updateVolume();                        // 0x4cfcd0
    bool updateFade(float dt);                  // 0x4cfd40: false when the fade has finished
    void checkFinished();                       // 0x4cfd90
    void fadeOut(float seconds);                // 0x4cfdd0: stops after that time; the volume itself does not change

    AudioBuffer* buffer;                        // +0x04
    State state = Created;                      // +0x08
    bool loop = false;                          // +0x0c
    bool notSuspended = true;                   // +0x0d
    float fadeLevel = 1.0f;                     // +0x10
    float fadeSpeed = 0.0f;                     // +0x14
    unsigned source = 0;                        // +0x18: OpenAL source, 0 = has no channel
    unsigned channel = 0;                       // +0x1c
};

// The sound card (0x4cc0c0).
class Audio {
public:
    explicit Audio(const struct AudioSettings& settings);
    ~Audio();                                   // 0x4cc240
    static Audio& instance() { return *current; }
    static bool exists() { return current != nullptr; }

    AudioBuffer* createBuffer(const AudioBufferDesc& desc);     // 0x4cc300: the caller owns it
    Sound* createSound(AudioBuffer* buffer);    // 0x4cc370: free it with SoundManager::destroy
    void suspend();                             // 0x4cc400
    void process();                             // 0x4cc410

    // Channels (bat::SoundChannelsManager, 0x4cfe00)
    bool takeChannel(unsigned& channel);        // 0x4cfee0
    void freeChannel(unsigned channel);

    bool enabled = false;                       // +0x04
    float musicVolume;                          // +0x0c: call SoundManager::updateVolumes after a change
    float effectsVolume;                        // +0x10
    float musicMaster;                          // +0x14
    float effectsMaster;                        // +0x18
    unsigned decodeBufferSize;                  // +0x1c
    std::vector<unsigned> sources;              // +0x2c

private:
    void createSources(unsigned wanted);        // 0x4cc440
    void* device = nullptr;                     // +0x24
    void* context = nullptr;                    // +0x28
    std::vector<bool> channelBusy;
    unsigned busyChannels = 0;
    unsigned nextChannel = 0;
    static Audio* current;                      // 0x5abfb0
};

// All existing sounds (0x4b91c0).
class SoundManager {
public:
    SoundManager() { current = this; }
    ~SoundManager() { current = nullptr; }
    static SoundManager& instance() { return *current; }
    static bool exists() { return current != nullptr; }

    void update(float dt);                      // 0x4c3de0
    void destroy(Sound*& sound);                // 0x4c3b70: deletes it and clears the pointer
    void suspendAll();                          // 0x4c3cd0
    void resumeAll();                           // 0x4c3d50
    void updateVolumes();                       // 0x4c4070
    bool addFading(Sound* sound);               // 0x4c3ef0: false if it is fading already
    void removeFading(Sound* sound);            // 0x4c3fc0
    void add(Sound* sound) { sounds.push_back(sound); }

private:
    std::list<Sound*> sounds;                   // +0x04
    std::list<Sound*> fading;                   // +0x20
    static SoundManager* current;               // 0x5ac088
};

}  // namespace bat
