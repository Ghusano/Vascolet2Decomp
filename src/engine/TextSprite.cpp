#include "engine/TextSprite.h"
#include "engine/MathUtil.h"

namespace bat {

// --- One line ---

// 0x4c8d00
TextLineSprite::TextLineSprite(const Font* font) : font(font) { addChild(&container); }

// 0x4c8df0
TextLineSprite::~TextLineSprite() {
    for (Sprite* letter : letters) delete letter;
}

// 0x4c8f00
void TextLineSprite::setText(const std::wstring& newText) {
    if (newText == currentText) return;
    layout(newText);
    currentText = newText;
}

// 0x4c8fd0
void TextLineSprite::layout(const std::wstring& newText) {
    while (letters.size() < newText.size()) {
        Sprite* letter = new Sprite;
        letters.push_back(letter);
        container.addChild(letter);
    }
    while (letters.size() > newText.size()) {
        delete letters.back();
        letters.pop_back();
    }

    lineWidth = 0.0f;
    float pen = 0.0f;
    size_t index = 0;
    for (Sprite* letter : letters) {
        const wchar_t c = newText[index++];
        letter->setImage(font->image(c));
        const float advance = font->width(c);
        letter->x = font->offsetX(c) + pen;
        letter->y = 0.0f;
        letter->color = color;
        pen += font->tracking() + advance;
        lineWidth += font->tracking() + advance;
    }
    lineWidth -= font->tracking();

    if (align == TextAlign::Left) alignLeft();
    else if (align == TextAlign::Right) alignRight();
    else alignCenter();
}

// 0x4c9470
void TextLineSprite::setColor(const Color& newColor) {
    color = newColor;
    for (Sprite* letter : letters) letter->color = newColor;
}

void TextLineSprite::alignLeft() {
    container.x = 0.0f;
    container.y = 0.0f;
    align = TextAlign::Left;
}

// 0x4c9400
void TextLineSprite::alignRight() {
    container.x = math::floor(0.5f - lineWidth);
    container.y = 0.0f;
    align = TextAlign::Right;
}

// 0x4c9390
void TextLineSprite::alignCenter() {
    container.x = math::floor(0.5f - lineWidth * 0.5f);
    container.y = 0.0f;
    align = TextAlign::Center;
}

// --- Several lines ---

// 0x4c54c0
TextSprite::TextSprite(const Font* font) : font(font) { addChild(&container); }

// 0x4c55b0
TextSprite::~TextSprite() {
    for (TextLineSprite* line : lines) delete line;
}

// 0x4c56d0
void TextSprite::setText(const std::wstring& newText) {
    if (newText == currentText) return;
    rebuild(newText);
    currentText = newText;
}

// 0x4c5770
void TextSprite::rebuild(const std::wstring& newText) {
    for (TextLineSprite* line : lines) delete line;
    lines.clear();
    for (const std::wstring& piece : wrap(newText)) {
        TextLineSprite* line = new TextLineSprite(font);
        line->setText(piece);
        line->setColor(color);
        container.addChild(line);
        lines.push_back(line);
    }

    if (align == TextAlign::Left) alignLeft();
    else if (align == TextAlign::Right) alignRight();
    else alignCenter();

    if (verticalAlign == VerticalAlign::Top) alignTop();
    else if (verticalAlign == VerticalAlign::Bottom) alignBottom();
    else alignMiddle();
}

// 0x4c5ac0
void TextSprite::alignLeft() {
    for (TextLineSprite* line : lines) line->alignLeft();
    align = TextAlign::Left;
}

// 0x4c5b40
void TextSprite::alignRight() {
    for (TextLineSprite* line : lines) line->alignRight();
    align = TextAlign::Right;
}

// 0x4c5a50
void TextSprite::alignCenter() {
    for (TextLineSprite* line : lines) line->alignCenter();
    align = TextAlign::Center;
}

void TextSprite::placeLines(float top) {
    const float step = font->lineHeight() + lineSpacing;
    for (size_t i = 0; i < lines.size(); ++i) lines[i]->y = math::floor(static_cast<float>(i) * step - top + 0.5f);
}

// 0x4c5c10
void TextSprite::alignTop() {
    placeLines(0.0f);
    verticalAlign = VerticalAlign::Top;
}

// 0x4c5d00
void TextSprite::alignBottom() {
    placeLines(static_cast<float>(lines.size()) * (font->lineHeight() + lineSpacing));
    verticalAlign = VerticalAlign::Bottom;
}

// 0x4c5e30
void TextSprite::alignMiddle() {
    placeLines(static_cast<float>(lines.size()) * (font->lineHeight() + lineSpacing) * 0.5f);
    verticalAlign = VerticalAlign::Middle;
}

// 0x4c5f60
std::list<std::wstring> TextSprite::wrap(const std::wstring& text) const {
    std::list<std::wstring> out;
    if (maxWidth == -1.0f) {
        std::wstring line;
        for (wchar_t c : text) {
            if (c == L'\n') {
                out.push_back(line);
                line.clear();
            } else {
                line += c;
            }
        }
        out.push_back(line);
        return out;
    }

    const float tracking = font->tracking();
    std::wstring line, word;
    float lineWidth = 0.0f, wordWidth = 0.0f;
    for (wchar_t c : text) {
        const float charWidth = font->width(c) + tracking;
        if (c != L'\n' && c != L' ') {
            word += c;
            wordWidth += charWidth;
            continue;
        }
        // The word is complete: does it still fit, after a space if it is not the first?
        const float gapWidth = lineWidth == 0.0f ? 0.0f : charWidth;
        const wchar_t* gap = lineWidth == 0.0f ? L"" : L" ";
        if (maxWidth < gapWidth + lineWidth + wordWidth) {
            addWrapped(out, line, lineWidth);
            line = word;
            lineWidth = charWidth + wordWidth;      // original quirk: counts the separator as part of the line
        } else if (c == L'\n') {
            out.push_back(line + gap + word);
            line.clear();
            lineWidth = 0.0f;
        } else {
            line += gap + word;
            lineWidth = gapWidth + wordWidth + lineWidth;
        }
        word.clear();
        wordWidth = 0.0f;
    }

    const float gapWidth = lineWidth == 0.0f ? 0.0f : font->width(L' ') + tracking;
    if (maxWidth < gapWidth + lineWidth + wordWidth) {
        addWrapped(out, line, lineWidth);
        addWrapped(out, word, wordWidth);
    } else {
        out.push_back(line + (lineWidth == 0.0f ? L"" : L" ") + word);
    }
    return out;
}

// 0x4c67c0
void TextSprite::addWrapped(std::list<std::wstring>& out, const std::wstring& piece, float width) const {
    if (!(width > 0.0f)) return;
    if (maxWidth > width) {
        out.push_back(piece);
        return;
    }
    // Too long even for a line of its own: cut it between letters.
    const float tracking = font->tracking();
    std::wstring part;
    float partWidth = 0.0f;
    for (wchar_t c : piece) {
        const float charWidth = font->width(c) + tracking;
        partWidth += charWidth;
        if (partWidth <= maxWidth) {
            part += c;
        } else {
            out.push_back(part);
            part.assign(1, c);
            partWidth = charWidth;
        }
    }
    out.push_back(part);
}

}  // namespace bat
