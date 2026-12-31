#include "assets/Fonts.h"

#include <algorithm>

#include "assets/Xml.h"
#include "engine/Log.h"

// 0x413390, 0x413610
FontMetrics::FontMetrics(const std::wstring& directory, const std::wstring& fontName, int borderSize, int extraTracking,
                         int extraLineSpacing)
    : name(fontName), border(borderSize), tracking(extraTracking), lineSpacing(extraLineSpacing) {
    assets::XmlDocument document;
    document.load(directory + fontName + L".xml");
    const assets::XmlNode* root = document.root();
    if (!root) return;
    imagePath = directory + root->attribute(L"file");
    for (const assets::XmlNode* node : root->childrenNamed(L"character")) {
        if (node->children.size() < 4) continue;
        // The original reads the four values by position: x, y, width, height.
        const int x = assets::toInt(node->children[0].text);
        const int y = assets::toInt(node->children[1].text);
        const int w = assets::toInt(node->children[2].text);
        const int h = assets::toInt(node->children[3].text);
        Glyph glyph;
        glyph.character = static_cast<wchar_t>(node->intAttribute(L"key"));
        glyph.x = x + border;
        glyph.y = y + border;
        glyph.width = w - 2 * border;
        glyph.height = h - 2 * border;
        glyph.drawWidth = glyph.width + (glyph.width & 1);
        glyph.drawHeight = glyph.height + (glyph.height & 1);
        glyphs.push_back(glyph);
    }
}

// 0x4117f0, 0x411c80
BatFont::BatFont(const FontMetrics& metrics) : metrics_(metrics) {
    bat::ImageMapDesc description;
    description.mode = bat::ImageMapDesc::Custom;
    description.fileName = metrics_.imagePath;
    description.regPointMode = 1;
    for (size_t i = 0; i < metrics_.glyphs.size(); ++i) {
        const Glyph& glyph = metrics_.glyphs[i];
        const bat::Rect rect{static_cast<float>(glyph.x), static_cast<float>(glyph.y),
                             static_cast<float>(glyph.drawWidth), static_cast<float>(glyph.drawHeight)};
        description.rects.push_back(rect);
        description.regPoints.push_back({0.0f, 0.0f});
        tallestGlyph_ = std::max(tallestGlyph_, rect.h);
        glyphIndex_.emplace(glyph.character, i);        // keeps the first one
        if (glyph.character == L'.') fallbackIndex_ = i;
    }
    if (metrics_.glyphs.empty()) {
        bat::logWarning(L"Font without letters: " + metrics_.name);
        metrics_.glyphs.emplace_back();                 // so that text can still be measured
        return;
    }
    images_ = std::make_unique<bat::ImageMap>(description);
}

// 0x411a00
BatFont::~BatFont() = default;

// 0x411b70
const Glyph& BatFont::glyph(wchar_t character) const {
    const auto found = glyphIndex_.find(character);
    return metrics_.glyphs[found == glyphIndex_.end() ? fallbackIndex_ : found->second];
}

// 0x411ae0
const bat::Image& BatFont::image(wchar_t character) const {
    static const bat::Image kNothing;
    if (!images_) return kNothing;
    const auto found = glyphIndex_.find(character);
    return images_->image(found == glyphIndex_.end() ? fallbackIndex_ : found->second);
}

// 0x411bf0
float BatFont::width(wchar_t character) const { return static_cast<float>(glyph(character).width); }
// 0x411c10
float BatFont::height(wchar_t character) const { return static_cast<float>(glyph(character).height); }
// 0x411c30
float BatFont::lineHeight() const { return tallestGlyph_ + static_cast<float>(metrics_.lineSpacing); }
// 0x411c50
float BatFont::tracking() const { return static_cast<float>(metrics_.tracking); }
// 0x411c60
float BatFont::offsetX(wchar_t character) const { return static_cast<float>(glyph(character).offsetX); }

FontLibrary* FontLibrary::current_ = nullptr;

// 0x4793e0
FontLibrary::FontLibrary(const std::wstring& directory) : directory_(directory) {
    current_ = this;
    add(L"hudfont", GameFont::Hud, 1, 0, 0);
    add(L"vasco2Font", GameFont::Vasco2, 3, 0, -5);
    add(L"ProFont", GameFont::ProFont, 3, 0, -3);
    add(L"PalatinoLinotype", GameFont::Palatino, 2, -4, 0);
    add(L"PalatinoLinotypeBig", GameFont::PalatinoBig, 2, -4, 0);
}

FontLibrary::~FontLibrary() { current_ = nullptr; }

// 0x4796d0
void FontLibrary::add(const std::wstring& name, GameFont id, int border, int tracking, int lineSpacing) {
    fonts_[id] = std::make_unique<BatFont>(FontMetrics(directory_, name, border, tracking, lineSpacing));
}

// 0x475a80, 0x475ae0
const BatFont* FontLibrary::font(GameFont id) const {
    const auto found = fonts_.find(id);
    return found == fonts_.end() ? nullptr : found->second.get();
}
