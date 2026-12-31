#include "engine/Audio.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <windows.h>
#include "engine/FileSystem.h"
#include "engine/Log.h"
#include "engine/Settings.h"
#include "engine/TestHooks.h"

namespace bat {

namespace {

// --- OpenAL, loaded at run time ---

enum : int {
    AL_PITCH = 0x1003, AL_POSITION = 0x1004, AL_VELOCITY = 0x1006, AL_LOOPING = 0x1007, AL_BUFFER = 0x1009,
    AL_GAIN = 0x100a, AL_ORIENTATION = 0x100f, AL_SOURCE_STATE = 0x1010, AL_STOPPED = 0x1014,
    AL_FORMAT_MONO8 = 0x1100, AL_FORMAT_MONO16 = 0x1101, AL_FORMAT_STEREO16 = 0x1103
};

struct OpenAl {
    void* (__cdecl* alcOpenDevice)(const char*);
    char (__cdecl* alcCloseDevice)(void*);
    void* (__cdecl* alcCreateContext)(void*, const int*);
    char (__cdecl* alcMakeContextCurrent)(void*);
    void (__cdecl* alcDestroyContext)(void*);
    void (__cdecl* alcSuspendContext)(void*);
    void (__cdecl* alcProcessContext)(void*);
    int (__cdecl* alGetError)();
    void (__cdecl* alListenerf)(int, float);
    void (__cdecl* alListener3f)(int, float, float, float);
    void (__cdecl* alListenerfv)(int, const float*);
    void (__cdecl* alGenSources)(int, unsigned*);
    void (__cdecl* alDeleteSources)(int, const unsigned*);
    void (__cdecl* alSourcef)(unsigned, int, float);
    void (__cdecl* alSource3f)(unsigned, int, float, float, float);
    void (__cdecl* alSourcei)(unsigned, int, int);
    void (__cdecl* alGetSourcei)(unsigned, int, int*);
    void (__cdecl* alSourcePlay)(unsigned);
    void (__cdecl* alSourcePause)(unsigned);
    void (__cdecl* alSourceStop)(unsigned);
    void (__cdecl* alGenBuffers)(int, unsigned*);
    void (__cdecl* alDeleteBuffers)(int, const unsigned*);
    void (__cdecl* alBufferData)(unsigned, int, const void*, int, int);
} al;

template <class F> bool find(HMODULE library, const char* name, F& function) {
    function = reinterpret_cast<F>(reinterpret_cast<void*>(GetProcAddress(library, name)));
    return function != nullptr;
}

bool loadOpenAl() {
    static const bool loaded = [] {
        HMODULE library = LoadLibraryW(L"OpenAL32.dll");
        if (!library) return false;
#define FIND(name) find(library, #name, al.name)
        return FIND(alcOpenDevice) && FIND(alcCloseDevice) && FIND(alcCreateContext) && FIND(alcMakeContextCurrent) &&
               FIND(alcDestroyContext) && FIND(alcSuspendContext) && FIND(alcProcessContext) && FIND(alGetError) &&
               FIND(alListenerf) && FIND(alListener3f) && FIND(alListenerfv) && FIND(alGenSources) &&
               FIND(alDeleteSources) && FIND(alSourcef) && FIND(alSource3f) && FIND(alSourcei) && FIND(alGetSourcei) &&
               FIND(alSourcePlay) && FIND(alSourcePause) && FIND(alSourceStop) && FIND(alGenBuffers) &&
               FIND(alDeleteBuffers) && FIND(alBufferData);
#undef FIND
    }();
    return loaded;
}

// --- libvorbisfile, from the game folder ---

struct VorbisInfo { int version; int channels; long rate; };    // the start of vorbis_info
struct VorbisCallbacks {
    size_t (__cdecl* read)(void*, size_t, size_t, void*);
    int (__cdecl* seek)(void*, long long, int);
    int (__cdecl* close)(void*);
    long (__cdecl* tell)(void*);
};

struct Vorbis {
    int (__cdecl* ov_open_callbacks)(void* source, void* file, char* initial, long bytes, VorbisCallbacks callbacks);
    VorbisInfo* (__cdecl* ov_info)(void* file, int link);
    long long (__cdecl* ov_pcm_total)(void* file, int link);
    long (__cdecl* ov_read)(void* file, char* buffer, int length, int bigEndian, int word, int isSigned, int* stream);
    int (__cdecl* ov_clear)(void* file);
} vorbis;

bool loadVorbis() {
    static const bool loaded = [] {
        std::wstring path = FileSystem::resolve(L"libvorbisfile.dll");
        std::replace(path.begin(), path.end(), L'/', L'\\');
        // With this flag its own libraries (libvorbis, libogg) are also found in the game folder.
        HMODULE library = LoadLibraryExW(path.c_str(), nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
        if (!library) return false;
        return find(library, "ov_open_callbacks", vorbis.ov_open_callbacks) &&
               find(library, "ov_info", vorbis.ov_info) && find(library, "ov_pcm_total", vorbis.ov_pcm_total) &&
               find(library, "ov_read", vorbis.ov_read) && find(library, "ov_clear", vorbis.ov_clear);
    }();
    return loaded;
}

size_t __cdecl readFile(void* data, size_t size, size_t count, void* file) {
    return std::fread(data, size, count, static_cast<FILE*>(file));
}
int __cdecl seekFile(void* file, long long offset, int origin) {
    return std::fseek(static_cast<FILE*>(file), static_cast<long>(offset), origin);
}
int __cdecl closeFile(void* file) { return std::fclose(static_cast<FILE*>(file)); }
long __cdecl tellFile(void* file) { return std::ftell(static_cast<FILE*>(file)); }

struct Samples {
    int format = 0;
    int rate = 0;
    std::vector<char> bytes;
};

// 0x4cc600
bool decode(const AudioBufferDesc& desc, unsigned chunkSize, Samples& samples) {
    if (!loadVorbis()) {
        logWarning(L"libvorbisfile.dll of the game could not be loaded");
        return false;
    }
    FILE* file = _wfopen(FileSystem::resolve(desc.fileName).c_str(), L"rb");
    if (!file) {
        logWarning(L"Cannot open sound " + desc.fileName);
        return false;
    }
    alignas(16) char stream[2048] = {};     // OggVorbis_File, about 720 bytes
    if (vorbis.ov_open_callbacks(file, stream, nullptr, 0, {readFile, seekFile, closeFile, tellFile}) < 0) {
        std::fclose(file);
        logWarning(L"Not an ogg file: " + desc.fileName);
        return false;
    }
    const VorbisInfo* info = vorbis.ov_info(stream, -1);
    const bool wide = desc.sampleSize == 1;
    // original quirk: two channels are always announced as 16 bits
    if (info->channels == 1) samples.format = wide ? AL_FORMAT_MONO16 : AL_FORMAT_MONO8;
    else samples.format = AL_FORMAT_STEREO16;
    samples.rate = info->rate;
    const int word = wide ? 2 : 1;
    const long long total = vorbis.ov_pcm_total(stream, -1);
    if (total > 0) samples.bytes.reserve(static_cast<size_t>(total) * word * info->channels);

    std::vector<char> chunk(chunkSize);
    int section = 0;
    long count;
    while ((count = vorbis.ov_read(stream, chunk.data(), static_cast<int>(chunkSize), 0, word, desc.signedSamples,
                                   &section)) > 0)
        samples.bytes.insert(samples.bytes.end(), chunk.begin(), chunk.begin() + count);
    vorbis.ov_clear(stream);                // closes the file too
    return true;
}

}  // namespace

// --- AudioBuffer ---

// 0x4cf920
AudioBuffer::AudioBuffer(const AudioBufferDesc& desc) : desc(desc) {
    if (desc.loadNow) load();
}

// 0x4cf9a0
AudioBuffer::~AudioBuffer() {
    if (handle && Audio::exists()) al.alDeleteBuffers(1, &handle);
}

// 0x4cfa00
bool AudioBuffer::load() {
    if (loaded || !Audio::exists() || !Audio::instance().enabled) return false;
    loaded = true;
    Samples samples;
    if (!decode(desc, Audio::instance().decodeBufferSize, samples)) return false;
    al.alGenBuffers(1, &handle);
    al.alBufferData(handle, samples.format, samples.bytes.data(), static_cast<int>(samples.bytes.size()),
                    samples.rate);
    return true;
}

// --- Sound ---

// 0x4cfa90
Sound::~Sound() {
    if (SoundManager::exists()) SoundManager::instance().removeFading(this);
    stop();
}

// 0x4cfad0
void Sound::play(bool repeat) {
    if (!Audio::exists() || !Audio::instance().enabled) return;
    if (source == 0) {
        unsigned free;
        if (!Audio::instance().takeChannel(free)) return;
        channel = free;
        source = Audio::instance().sources[free];
        al.alSourcef(source, AL_PITCH, 1.0f);
        al.alSource3f(source, AL_POSITION, 0.0f, 0.0f, 0.0f);
        al.alSource3f(source, AL_VELOCITY, 0.0f, 0.0f, 0.0f);
        al.alSourcei(source, AL_LOOPING, 0);
        updateVolume();
        buffer->load();
        al.alSourcei(source, AL_BUFFER, static_cast<int>(buffer->handle));
    }
    loop = repeat;
    state = Playing;
    al.alSourcei(source, AL_LOOPING, repeat ? 1 : 0);
    al.alSourcePlay(source);
}

// 0x4cfbf0
void Sound::pause() {
    if (!Audio::exists() || !Audio::instance().enabled || source == 0 || state != Playing) return;
    state = Paused;
    al.alSourcePause(source);
}

// 0x4cfc20
void Sound::stop() {
    if (!Audio::exists() || !Audio::instance().enabled || source == 0) return;
    state = Stopped;
    al.alSourceStop(source);
    al.alSourcei(source, AL_BUFFER, 0);
    source = 0;
    Audio::instance().freeChannel(channel);
}

// 0x4cfc90
void Sound::suspend() {
    if (!notSuspended || state != Playing) return;
    pause();
    notSuspended = false;
}

// 0x4cfcb0
void Sound::resume() {
    if (notSuspended) return;
    play(loop);
    notSuspended = true;
}

// 0x4cfcd0. original quirk: fadeLevel is not used, so a fading sound stays loud and then stops.
void Sound::updateVolume() {
    if (!Audio::exists() || !Audio::instance().enabled || source == 0) return;
    const Audio& audio = Audio::instance();
    const float volume = buffer->desc.kind == SoundKind::Effect ? audio.effectsMaster * audio.effectsVolume
                                                                : audio.musicMaster * audio.musicVolume;
    al.alSourcef(source, AL_GAIN, volume * buffer->desc.volume);
}

// 0x4cfd40
bool Sound::updateFade(float dt) {
    fadeLevel = dt * fadeSpeed + fadeLevel;
    if (fadeLevel > 0.0f) {
        updateVolume();
        return true;
    }
    fadeLevel = 1.0f;
    fadeSpeed = 0.0f;
    stop();
    return false;
}

// 0x4cfd90
void Sound::checkFinished() {
    if (state != Playing) return;
    int sourceState = 0;
    al.alGetSourcei(source, AL_SOURCE_STATE, &sourceState);
    if (sourceState == AL_STOPPED) stop();
}

// 0x4cfdd0
void Sound::fadeOut(float seconds) {
    if (!SoundManager::instance().addFading(this)) return;
    fadeLevel = 1.0f;
    fadeSpeed = -1.0f / seconds;
}

// --- Audio ---

Audio* Audio::current = nullptr;

// 0x4cc0c0
Audio::Audio(const AudioSettings& settings)
    : musicVolume(settings.musicVolume), effectsVolume(settings.effectsVolume), musicMaster(settings.musicMaster),
      effectsMaster(settings.effectsMaster), decodeBufferSize(settings.decodeBufferSize) {
    current = this;
    if (!loadOpenAl()) {
        logWarning(L"OpenAL32.dll is not installed: no sound");
        return;
    }
    device = al.alcOpenDevice(settings.softwareDevice ? "Generic Software" : nullptr);
    if (!device && settings.softwareDevice) {
        // Rebuild only: the original stays silent when this device does not exist.
        logWarning(L"No OpenAL device \"Generic Software\": using the default one");
        device = al.alcOpenDevice(nullptr);
    }
    if (!device) {
        logWarning(L"No sound device");
        return;
    }
    enabled = true;
    context = al.alcCreateContext(device, nullptr);
    al.alcMakeContextCurrent(context);
    al.alGetError();
    al.alListener3f(AL_POSITION, 0.0f, 0.0f, 0.0f);
    al.alListener3f(AL_VELOCITY, 0.0f, 0.0f, 0.0f);
    const float orientation[6] = {0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f};
    al.alListenerfv(AL_ORIENTATION, orientation);
    if (testhooks::muted()) al.alListenerf(AL_GAIN, 0.0f);
    createSources(settings.channels);
}

// 0x4cc240
Audio::~Audio() {
    if (enabled) {
        if (!sources.empty()) al.alDeleteSources(static_cast<int>(sources.size()), sources.data());
        al.alcMakeContextCurrent(nullptr);
        al.alcDestroyContext(context);
        al.alcCloseDevice(device);
    }
    current = nullptr;
}

// 0x4cc440
void Audio::createSources(unsigned wanted) {
    while (sources.size() < wanted) {
        unsigned source = 0;
        al.alGenSources(1, &source);
        if (al.alGetError() != 0) break;
        sources.push_back(source);
    }
    channelBusy.assign(sources.size(), false);
}

AudioBuffer* Audio::createBuffer(const AudioBufferDesc& desc) { return new AudioBuffer(desc); }     // 0x4cc300

// 0x4cc370
Sound* Audio::createSound(AudioBuffer* buffer) {
    Sound* sound = new Sound(buffer);
    SoundManager::instance().add(sound);
    return sound;
}

void Audio::suspend() { if (enabled) al.alcSuspendContext(context); }       // 0x4cc400
void Audio::process() { if (enabled) al.alcProcessContext(context); }       // 0x4cc410

// 0x4cfee0: the next free one after the last one given out
bool Audio::takeChannel(unsigned& channel) {
    const unsigned count = static_cast<unsigned>(sources.size());
    if (busyChannels == count) return false;
    for (unsigned tries = 0; tries < count; ++tries) {
        const unsigned candidate = nextChannel;
        nextChannel = (nextChannel + 1) % count;
        if (!channelBusy[candidate]) {
            channelBusy[candidate] = true;
            ++busyChannels;
            channel = candidate;
            return true;
        }
    }
    return false;
}

void Audio::freeChannel(unsigned channel) {
    if (channel >= channelBusy.size()) return;
    channelBusy[channel] = false;
    --busyChannels;
}

// --- SoundManager ---

SoundManager* SoundManager::current = nullptr;

// 0x4c3de0
void SoundManager::update(float dt) {
    for (auto it = fading.begin(); it != fading.end();) {
        if ((*it)->updateFade(dt)) ++it;
        else it = fading.erase(it);
    }
    if (!Audio::exists() || !Audio::instance().enabled) return;
    for (Sound* sound : sounds) sound->checkFinished();
}

// 0x4c3b70
void SoundManager::destroy(Sound*& sound) {
    auto found = std::find(sounds.begin(), sounds.end(), sound);
    if (found == sounds.end()) return;
    sounds.erase(found);
    delete sound;
    sound = nullptr;
}

// 0x4c3cd0
void SoundManager::suspendAll() {
    for (Sound* sound : sounds) sound->suspend();
}

// 0x4c3d50
void SoundManager::resumeAll() {
    for (Sound* sound : sounds) sound->resume();
}

// 0x4c4070
void SoundManager::updateVolumes() {
    for (Sound* sound : sounds) sound->updateVolume();
}

// 0x4c3ef0
bool SoundManager::addFading(Sound* sound) {
    if (std::find(fading.begin(), fading.end(), sound) != fading.end()) return false;
    fading.push_back(sound);
    return true;
}

// 0x4c3fc0
void SoundManager::removeFading(Sound* sound) { fading.remove(sound); }

}  // namespace bat
