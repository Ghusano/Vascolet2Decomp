// Sprite sheets: `<name>.xml` + one PNG. Each entry of a sheet is one named picture.
#pragma once
#include <map>
#include <memory>
#include <string>
#include "engine/ImageMap.h"

// One sprite sheet (0x24 bytes, vtable 0x56ae50).
class ImageLibrary {
public:
    ImageLibrary(const std::wstring& directory, const std::wstring& name);       // 0x41a9c0, reads the file: 0x41ab10
    ~ImageLibrary();                                                             // 0x41aa50

    const bat::Image* image(const std::wstring& imageName) const;                // 0x41ef20: nullptr if unknown
    const bat::ImageMap* imageMap(const std::wstring& imageName) const;          // nullptr if unknown
    const std::map<std::wstring, std::unique_ptr<bat::ImageMap>>& images() const { return images_; }

private:
    std::map<std::wstring, std::unique_ptr<bat::ImageMap>> images_;              // +0x04
};

// Several sprite sheets by name (vtable 0x56ae68).
class ImageLibraryManager {
public:
    void load(const std::wstring& name, const std::wstring& directory);          // 0x41c170
    const ImageLibrary* library(const std::wstring& name) const;                 // 0x46ea10: nullptr + warning if unknown
    const std::map<std::wstring, std::unique_ptr<ImageLibrary>>& libraries() const { return libraries_; }

private:
    std::map<std::wstring, std::unique_ptr<ImageLibrary>> libraries_;
};
