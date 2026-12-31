#include "assets/ImageLibrary.h"

#include "assets/Xml.h"
#include "engine/Log.h"

// 0x41a9c0, 0x41ab10
ImageLibrary::ImageLibrary(const std::wstring& directory, const std::wstring& name) {
    assets::XmlDocument file;
    file.load(directory + name + L".xml");
    for (const assets::XmlNode* node : file.document.select(L"LibraryInfo/data/SpriteData")) {
        const std::vector<float> axis = assets::toFloatList(node->attribute(L"axis"));
        const std::vector<float> rect = assets::toFloatList(node->attribute(L"sourceRect"));
        const std::wstring keyName = node->attribute(L"keyName");
        if (axis.size() < 2 || rect.size() < 4) {
            bat::logWarning(L"Incomplete picture " + keyName + L" in " + directory + name + L".xml");
            continue;
        }
        bat::ImageMapDesc description;
        description.mode = bat::ImageMapDesc::Single;
        description.fileName = directory + node->attribute(L"sourceImage") + L".png";
        description.regPointMode = 1;
        description.regPoint = {axis[0], axis[1]};
        description.rect = {rect[0], rect[1], rect[2], rect[3]};
        images_[keyName] = std::make_unique<bat::ImageMap>(description);
    }
}

// 0x41aa50
ImageLibrary::~ImageLibrary() = default;

// 0x41ef20
const bat::Image* ImageLibrary::image(const std::wstring& imageName) const {
    const bat::ImageMap* map = imageMap(imageName);
    return map ? &map->image(0) : nullptr;
}

const bat::ImageMap* ImageLibrary::imageMap(const std::wstring& imageName) const {
    const auto found = images_.find(imageName);
    return found == images_.end() ? nullptr : found->second.get();
}

// 0x41c170
void ImageLibraryManager::load(const std::wstring& name, const std::wstring& directory) {
    libraries_[name] = std::make_unique<ImageLibrary>(directory, name);
}

// 0x46ea10
const ImageLibrary* ImageLibraryManager::library(const std::wstring& name) const {
    const auto found = libraries_.find(name);
    if (found == libraries_.end()) {
        bat::logWarning(L"Image library not found: " + name);
        return nullptr;
    }
    return found->second.get();
}
