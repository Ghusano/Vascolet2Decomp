#include "engine/Texture.h"
#include <windows.h>
#include <d3dx9.h>
#include "engine/FileSystem.h"
#include "engine/Log.h"
#include "engine/MathUtil.h"
#include "engine/Renderer.h"

namespace bat {

// 0x4ceb20, 0x4cee70
Texture::Texture(const std::wstring& path) : path(path) {
    // The size is that of the file, while Direct3D rounds the texture up to powers of two without scaling it.
    // original quirk: a picture of any other size is therefore shown wrongly (all pictures of the game fit).
    D3DXIMAGE_INFO info = {};
    const HRESULT result = D3DXCreateTextureFromFileExW(
        Renderer::instance().device(), FileSystem::resolve(path).c_str(), D3DX_DEFAULT, D3DX_DEFAULT, 1, 0,
        D3DFMT_UNKNOWN, D3DPOOL_MANAGED, D3DX_FILTER_NONE, D3DX_FILTER_NONE, 0, &info, nullptr, &handle);
    if (FAILED(result)) {
        logWarning(L"Cannot load picture " + path);
        handle = nullptr;
        return;
    }
    width = info.Width;
    height = info.Height;
}

Texture::~Texture() {
    if (handle) handle->Release();
}

// 0x4cf260
int Texture::countTransparentPixels(const Rect& area) const {
    D3DLOCKED_RECT locked;
    if (!handle || FAILED(handle->LockRect(0, &locked, nullptr, 0))) return 0;
    const unsigned left = static_cast<unsigned>(math::floor(area.x)), top = static_cast<unsigned>(math::floor(area.y));
    const unsigned columns = static_cast<unsigned>(math::floor(area.w));
    const unsigned rows = static_cast<unsigned>(math::floor(area.h));
    int count = 0;
    const DWORD* pixels = static_cast<const DWORD*>(locked.pBits);
    for (unsigned row = 0; row < rows; ++row) {
        const DWORD* pixel = pixels + (top + row) * width + left;     // original quirk: ignores the pitch
        for (unsigned column = 0; column < columns; ++column, ++pixel)
            if ((*pixel & 0xff000000) == 0) ++count;
    }
    handle->UnlockRect(0);
    return count;
}

TextureManager* TextureManager::current = nullptr;

TextureManager::TextureManager() { current = this; }

// 0x4cf500
TextureManager::~TextureManager() {
    clear();
    current = nullptr;
}

// 0x4cf570
Texture* TextureManager::acquire(const std::wstring& path) {
    auto found = textures.find(path);
    if (found == textures.end()) found = textures.insert({path, Entry{new Texture(path), 0}}).first;
    ++found->second.users;
    return found->second.texture;
}

// 0x4cf650
void TextureManager::release(const std::wstring& path) {
    auto found = textures.find(path);
    if (found == textures.end() || --found->second.users > 0) return;
    delete found->second.texture;
    textures.erase(found);
}

// 0x4cf720
void TextureManager::clear() {
    for (auto& item : textures) delete item.second.texture;
    textures.clear();
}

}  // namespace bat
