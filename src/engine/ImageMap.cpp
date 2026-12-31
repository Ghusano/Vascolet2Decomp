#include "engine/ImageMap.h"

namespace bat {

// 0x4ba890
ImageMap::ImageMap(const ImageMapDesc& desc) {
    switch (desc.mode) {
    case ImageMapDesc::Cell:
    case ImageMapDesc::CellCount: {
        const unsigned count = desc.mode == ImageMapDesc::Cell ? desc.cellCountY * desc.cellCountX : desc.count;
        images.reserve(count);
        for (unsigned i = 0; i < count; ++i) {
            const unsigned column = desc.rowOrder ? i % desc.cellCountX : i / desc.cellCountY;
            const unsigned row = desc.rowOrder ? i / desc.cellCountX : i % desc.cellCountY;
            Rect cell = desc.rect;
            cell.x = static_cast<float>(column) * desc.rect.w + desc.rect.x;
            cell.y = static_cast<float>(row) * desc.rect.h + desc.rect.y;
            add(desc, &cell, desc.regPoint);
        }
        break;
    }
    case ImageMapDesc::Single:
        add(desc, &desc.rect, desc.regPoint);
        break;
    case ImageMapDesc::Custom: {
        auto regPoint = desc.regPoints.begin();
        for (const Rect& rect : desc.rects) {
            Vec2 point = desc.regPoint;
            if (desc.regPointMode == ImageMapDesc::CustomPoint && regPoint != desc.regPoints.end()) point = *regPoint++;
            add(desc, &rect, point);
        }
        break;
    }
    case ImageMapDesc::Full:
        add(desc, nullptr, desc.regPoint);
        break;
    }
}

// 0x4c6b50
void ImageMap::add(const ImageMapDesc& desc, const Rect* area, const Vec2& regPoint) {
    Image image;
    image.texture = TextureManager::instance().acquire(desc.fileName);
    if (area) {
        image.rect = *area;
    } else {
        image.rect.w = static_cast<float>(image.texture->width);
        image.rect.h = static_cast<float>(image.texture->height);
    }
    if (desc.regPointMode == ImageMapDesc::Centre) {
        image.registration.x = image.rect.w * 0.5f;
        image.registration.y = image.rect.h * 0.5f;
    } else {
        image.registration = regPoint;
    }
    images.push_back(image);
}

// 0x4bae90
ImageMap::~ImageMap() {
    if (!TextureManager::exists()) return;
    for (const Image& image : images) {
        const std::wstring path = image.texture->path;  // a copy: the texture may go away
        TextureManager::instance().release(path);
    }
}

}  // namespace bat
