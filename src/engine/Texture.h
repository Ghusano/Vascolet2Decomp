// Textures, shared by path and counted by users.
#pragma once
#include <map>
#include <string>
#include "engine/Types.h"

struct IDirect3DTexture9;

namespace bat {

// 0x4ceb20. Loaded without scaling, mipmaps or colour key, in Direct3D's managed memory.
class Texture {
public:
    explicit Texture(const std::wstring& path);
    ~Texture();
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    // 0x4cf260: how many pixels of the rectangle are fully transparent (0 = solid picture). 32-bit pictures only.
    int countTransparentPixels(const Rect& area) const;

    std::wstring path;                      // +0x04
    unsigned width = 0, height = 0;         // +0x2c, +0x30: size of the picture in the file
    IDirect3DTexture9* handle = nullptr;    // +0x34
};

// 0x4cf450
class TextureManager {
public:
    TextureManager();
    ~TextureManager();                                  // 0x4cf500
    static TextureManager& instance() { return *current; }
    static bool exists() { return current != nullptr; }

    Texture* acquire(const std::wstring& path);         // 0x4cf570: loads it the first time
    void release(const std::wstring& path);             // 0x4cf650: frees it when nobody uses it any more
    void clear();                                       // 0x4cf720

private:
    struct Entry { Texture* texture; int users; };
    std::map<std::wstring, Entry> textures;             // +0x10
    static TextureManager* current;                     // 0x5ac0d4
};

}  // namespace bat
