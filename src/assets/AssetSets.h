// The groups of pictures and animations each part of the game loads.
#pragma once
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "assets/Animation.h"
#include "assets/ImageLibrary.h"

// Single pictures by name (ImageMapMapManager in the original).
class ImageMapManager {
public:
    void add(const std::wstring& name, const bat::ImageMapDesc& description);
    void remove(const std::wstring& name);                                       // 0x47c8d0
    const bat::ImageMap* imageMap(const std::wstring& name) const;               // nullptr + warning if unknown
    const bat::Image* image(const std::wstring& name) const;                     // its first picture
    bool contains(const std::wstring& name) const { return maps_.count(name) != 0; }
    size_t size() const { return maps_.size(); }

private:
    std::map<std::wstring, std::unique_ptr<bat::ImageMap>> maps_;
};

// Reads `<assets><asset nameId location mode ...><rect/></asset></assets>` files (0x46fe80).
// Each file is only read once. Returns the names that were added.
class XMLAssetsParser {
public:
    std::vector<std::wstring> parse(const std::wstring& path, ImageMapManager& target);   // 0x46fee0, 0x470110

private:
    std::vector<std::wstring> parsedFiles_;                     // +0x20
};

// Base of the sets that exist once. The set is created with `new` by a screen and found through instance().
template <class T>
class AssetSingleton {
public:
    static T& instance() { return *current_; }
    static bool exists() { return current_ != nullptr; }
    AssetSingleton(const AssetSingleton&) = delete;
    AssetSingleton& operator=(const AssetSingleton&) = delete;

protected:
    AssetSingleton() { current_ = static_cast<T*>(this); }
    ~AssetSingleton() { current_ = nullptr; }

private:
    static inline T* current_ = nullptr;
};

// Sprite sheets of all characters, HUD, skip, win and game over (0x479cc0, global 0x5abf74).
class ImageLibraryAssets : public ImageLibraryManager, public AssetSingleton<ImageLibraryAssets> {
public:
    ImageLibraryAssets();
};

// Animations of all characters (0x476440, global 0x5abf78).
class AnimLibraryAssets : public AssetSingleton<AnimLibraryAssets> {
public:
    AnimLibraryAssets();
    const AnimLibrary* library(const std::wstring& name) const;                  // nullptr + warning if unknown
    const std::map<std::wstring, std::unique_ptr<AnimLibrary>>& libraries() const { return libraries_; }

private:
    std::map<std::wstring, std::unique_ptr<AnimLibrary>> libraries_;
};

// Pictures listed in assets/data/generalAssets.xml (0x479a50, global 0x5abf8c).
class GeneralAssets : public ImageMapManager, public AssetSingleton<GeneralAssets> {
public:
    explicit GeneralAssets(const std::wstring& path);
    const std::vector<std::wstring>& names() const { return names_; }

private:
    XMLAssetsParser parser_;
    std::vector<std::wstring> names_;
};

// Menu sheets plus the four 512x384 backgrounds: background_menu, background_credits, background_help,
// background_level (0x47cc70, global 0x5abf7c).
class MenuAssets : public ImageLibraryManager, public ImageMapManager, public AssetSingleton<MenuAssets> {
public:
    MenuAssets();
};

// The sheet of the loading screen: "loading" (0x47ca70, global 0x5ac0a4).
class LoadingAssets : public ImageLibraryManager, public AssetSingleton<LoadingAssets> {
public:
    LoadingAssets();
};

enum class TileOpacity { Empty = 0, PartlyTransparent = 1, Opaque = 2 };

// The 32x32 tiles of the current level's tile set (0x47bbc0, global 0x5ac0a0).
class LevelAssets : public ImageMapManager, public AssetSingleton<LevelAssets> {
public:
    static constexpr unsigned kTileSize = 32;
    LevelAssets() = default;
    void loadTileSet(const std::wstring& imagePath);            // 0x47bdc0

    std::vector<TileOpacity> tileOpacity;                       // +0x48: by tile number (0 = first tile)
    std::vector<const bat::Image*> tiles;                       // +0x60: nullptr for empty tiles
};
