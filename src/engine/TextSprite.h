// Text made of one sprite per letter: a single line, and a block of lines with word wrapping.
#pragma once
#include <list>
#include <string>
#include <vector>
#include "engine/DisplayObject.h"
#include "engine/Font.h"
#include "engine/Sprite.h"

namespace bat {

enum class TextAlign { Left = 0, Right = 1, Center = 2 };           // TextSprite+0x148, TextLineSprite+0x168
enum class VerticalAlign { Middle = 2, Top = 3, Bottom = 4 };       // TextSprite+0x14c

class TextLineSprite : public DisplayObject {   // vtable 0x579a44
public:
    explicit TextLineSprite(const Font* font);              // 0x4c8d00
    ~TextLineSprite() override;                             // 0x4c8df0
    virtual void setText(const std::wstring& newText);      // slot 12, 0x4c8f00
    virtual const std::wstring& text() const { return currentText; }    // slot 13, 0x4c8fc0

    void setColor(const Color& newColor);                   // 0x4c9470
    void alignLeft();                                       // inlined in 0x4c8fd0 and 0x4c5ac0
    void alignRight();                                      // 0x4c9400
    void alignCenter();                                     // 0x4c9390
    float width() const { return lineWidth; }

private:
    void layout(const std::wstring& newText);               // 0x4c8fd0

    std::wstring currentText;                               // +0x94
    std::list<Sprite*> letters;                             // +0xb0
    const Font* font;                                       // +0xcc
    DisplayObject container;                                // +0xd0: moved sideways by the alignment
    float lineWidth = 0.0f;                                 // +0x164
    TextAlign align = TextAlign::Left;                      // +0x168
};

class TextSprite : public DisplayObject {       // vtable 0x579674
public:
    explicit TextSprite(const Font* font);                  // 0x4c54c0
    ~TextSprite() override;                                 // 0x4c55b0
    virtual void setText(const std::wstring& newText);      // slot 12, 0x4c56d0: does nothing if it is the same
    virtual const std::wstring& text() const { return currentText; }    // slot 13

    void rebuild(const std::wstring& newText);              // 0x4c5770: always; use it after changing color/maxWidth
    void alignLeft();                                       // 0x4c5ac0
    void alignRight();                                      // 0x4c5b40
    void alignCenter();                                     // 0x4c5a50
    void alignTop();                                        // 0x4c5c10
    void alignBottom();                                     // 0x4c5d00
    void alignMiddle();                                     // 0x4c5e30

    float maxWidth = -1.0f;                                 // +0x168: -1 = no word wrapping
    float lineSpacing = 0.0f;                               // +0x16c: added to the font's line height
    const Font* font;                                       // +0xb0

    const std::vector<TextLineSprite*>& lineSprites() const { return lines; }

private:
    std::list<std::wstring> wrap(const std::wstring& text) const;                       // 0x4c5f60
    void addWrapped(std::list<std::wstring>& out, const std::wstring& piece, float width) const;    // 0x4c67c0
    void placeLines(float top);

    std::wstring currentText;                               // +0x94
    DisplayObject container;                                // +0xb4
    TextAlign align = TextAlign::Left;                      // +0x148
    VerticalAlign verticalAlign = VerticalAlign::Top;       // +0x14c
    std::vector<TextLineSprite*> lines;                     // +0x150
};

}  // namespace bat
