#include "assets/StringTable.h"

#include "assets/Xml.h"

BatStringTable* BatStringTable::current_ = nullptr;

namespace {
// 0x4171e0: turns every "\n" written in the file into a line break
void replaceLineBreaks(std::wstring& text) {
    for (size_t i = 0; i + 1 < text.size(); ++i)
        if (text[i] == L'\\' && text[i + 1] == L'n') text.replace(i, 2, L"\n");
}
}  // namespace

// 0x416c90, 0x416e70
BatStringTable::BatStringTable(const std::wstring& path) {
    current_ = this;
    assets::XmlDocument file;
    file.load(path);
    for (const assets::XmlNode* node : file.document.select(L"data/texts/node")) {
        std::wstring text = node->attribute(L"text");
        replaceLineBreaks(text);
        texts_.emplace(node->attribute(L"key"), text);      // keeps the first one
    }
}

// 0x416d50
BatStringTable::~BatStringTable() { current_ = nullptr; }

// 0x416e00
const std::wstring& BatStringTable::text(const std::wstring& key) const {
    const auto found = texts_.find(key);
    return found == texts_.end() ? missingText_ : found->second;
}
