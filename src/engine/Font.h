// What text sprites need to know about a font. BatFont (assets) implements it.
#pragma once
#include "engine/ImageMap.h"

namespace bat {

// Vtable 0x56aabc
class Font {
public:
    virtual ~Font() {}                                      // slot 0
    virtual const Image& image(wchar_t c) const = 0;        // slot 1
    virtual float width(wchar_t c) const = 0;               // slot 2
    virtual float height(wchar_t c) const = 0;              // slot 3
    virtual float lineHeight() const = 0;                   // slot 4
    virtual float tracking() const { return 1.0f; }         // slot 5, 0x4ba7d0: space between letters
    virtual float offsetX(wchar_t) const { return 0.0f; }   // slot 6, 0x4ba7e0: moves the letter sideways
};

}  // namespace bat
