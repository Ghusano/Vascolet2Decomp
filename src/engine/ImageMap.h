// Pictures cut out of a texture, and tables of them.
#pragma once
#include <cstddef>
#include <list>
#include <string>
#include <vector>
#include "engine/Texture.h"
#include "engine/Types.h"

namespace bat {

// One picture (28 bytes in the original; a copy of it sits in every Sprite at +0x94).
struct Image {
    Texture* texture = nullptr;     // +0x00
    Rect rect;                      // +0x04: part of the texture, in pixels
    Vec2 registration;              // +0x14: point of the picture that is put at the sprite's position
};
using SpriteFrame = Image;

// 0x412de0 (reset), 0x412ea0
struct ImageMapDesc {
    enum Mode { Full = 0, Cell = 1, CellCount = 2, Single = 3, Custom = 4 };
    enum RegPointMode { Centre = 0, CustomPoint = 1 };

    std::wstring fileName;          // +0x08
    Mode mode = Full;               // +0x24: cells of a grid, one rectangle, a list, or the whole picture
    int renderingMode = 1;          // +0x28: only stored in the texture, never used
    float unknown2c = 0.5f;         // +0x2c: same
    Rect rect;                      // +0x30: first cell / the rectangle
    unsigned cellCountX = 0;        // +0x40
    unsigned cellCountY = 0;        // +0x44
    unsigned count = 0;             // +0x48: only for CellCount
    int regPointMode = Centre;      // +0x4c
    Vec2 regPoint;                  // +0x50
    std::list<Rect> rects;          // +0x58: only for Custom
    std::list<Vec2> regPoints;      // +0x74: only for Custom with CustomPoint
    bool rowOrder = true;           // +0x90: count along the rows first
};

class ImageMap {
public:
    explicit ImageMap(const ImageMapDesc& desc);    // 0x4ba890
    ~ImageMap();                                    // 0x4bae90
    ImageMap(const ImageMap&) = delete;
    ImageMap& operator=(const ImageMap&) = delete;

    std::size_t size() const { return images.size(); }
    const Image& image(std::size_t index) const { return images[index]; }

private:
    void add(const ImageMapDesc& desc, const Rect* area, const Vec2& regPoint);     // 0x4c6b50
    std::vector<Image> images;
};

}  // namespace bat
