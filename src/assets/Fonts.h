// Bitmap fonts: `lang/fonts/<name>.xml` + PNG.
#pragma once
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "engine/Font.h"
#include "engine/ImageMap.h"

// Keys of the original's eGameFonts enum. The names are ours, taken from the files they load.
enum class GameFont { Palatino = 0, PalatinoBig = 1, ProFont = 2, Vasco2 = 3, Hud = 4 };

// One letter (0x20 bytes).
struct Glyph {
    wchar_t character = 0;                  // +0x00
    int x = 0, y = 0;                       // +0x04: position in the PNG, border already removed
    int drawWidth = 0, drawHeight = 0;      // +0x0c: size of the picture, rounded up to even numbers
    int width = 0, height = 0;              // +0x14: size used to lay out text
    int offsetX = 0;                        // +0x1c: always 0
};

// Contents of the font file plus the spacing chosen in FontLibrary (0x413390, 0x413610).
struct FontMetrics {
    FontMetrics(const std::wstring& directory, const std::wstring& name, int border, int tracking, int lineSpacing);
    std::wstring name;                      // +0x00
    std::wstring imagePath;                 // +0x1c
    int border = 0;                         // +0x38: pixels cut from every side of each letter
    int tracking = 0;                       // +0x3c: extra pixels between letters
    int lineSpacing = 0;                    // +0x40: extra pixels between lines
    std::vector<Glyph> glyphs;              // +0x44
};

class BatFont : public bat::Font {
public:
    explicit BatFont(const FontMetrics& metrics);               // 0x4117f0, 0x411c80
    ~BatFont() override;                                        // 0x411a00

    const bat::Image& image(wchar_t character) const override;  // 0x411ae0: unknown letters use the fallback letter
    float width(wchar_t character) const override;              // 0x411bf0
    float height(wchar_t character) const override;             // 0x411c10
    float lineHeight() const override;                          // 0x411c30: tallest picture + line spacing
    float tracking() const override;                            // 0x411c50
    float offsetX(wchar_t character) const override;            // 0x411c60: always 0

    const Glyph& glyph(wchar_t character) const;                // 0x411b70
    bool contains(wchar_t character) const { return glyphIndex_.count(character) != 0; }
    const FontMetrics& metrics() const { return metrics_; }

private:
    FontMetrics metrics_;                                       // +0x04
    std::unique_ptr<bat::ImageMap> images_;                     // +0x60: one picture per letter
    std::map<wchar_t, size_t> glyphIndex_;                      // +0x64 and +0x84
    float tallestGlyph_ = 0.0f;                                 // +0xa4
    size_t fallbackIndex_ = 0;                                  // +0xa8: '.' if the font has it, else the first letter
};

// All fonts of the game (0x4793e0, global 0x5abf88).
class FontLibrary {
public:
    explicit FontLibrary(const std::wstring& directory);        // the game passes assets/lang/fonts/
    ~FontLibrary();
    static FontLibrary& instance() { return *current_; }
    static bool exists() { return current_ != nullptr; }
    const BatFont* font(GameFont id) const;

private:
    void add(const std::wstring& name, GameFont id, int border, int tracking, int lineSpacing);   // 0x4796d0
    std::wstring directory_;                                    // +0x2c
    std::map<GameFont, std::unique_ptr<BatFont>> fonts_;
    static FontLibrary* current_;
};
