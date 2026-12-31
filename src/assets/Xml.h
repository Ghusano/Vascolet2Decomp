// Small tolerant XML reader. It replaces the two libraries of the original (TinyXML and pugixml).
#pragma once
#include <deque>
#include <string>
#include <utility>
#include <vector>

namespace assets {

class XmlNode {
public:
    std::wstring name;                                          // empty for the document itself
    std::wstring text;                                          // all character data directly inside, entities decoded
    std::vector<std::pair<std::wstring, std::wstring>> attributes;  // in file order
    std::deque<XmlNode> children;                               // child elements, in file order

    bool hasAttribute(const std::wstring& attribute) const { return findAttribute(attribute) != nullptr; }
    const std::wstring* findAttribute(const std::wstring& attribute) const;      // nullptr if missing
    std::wstring attribute(const std::wstring& attribute, const std::wstring& fallback = L"") const;
    int intAttribute(const std::wstring& attribute, int fallback = 0) const;     // fallback only if missing
    float floatAttribute(const std::wstring& attribute, float fallback = 0.0f) const;

    const XmlNode* child(const std::wstring& childName) const;                   // first one, nullptr if none
    std::vector<const XmlNode*> childrenNamed(const std::wstring& childName) const;
    // Follows a path such as L"ExportedData/Animations/Animation" and returns every match in file order.
    std::vector<const XmlNode*> select(const std::wstring& path) const;
};

class XmlDocument {
public:
    // Both return false (and log a warning) when nothing usable was read. Damaged files keep what could be read.
    bool load(const std::wstring& relativePath);
    bool parse(const std::string& bytes);

    XmlNode document;                                           // its children are the top-level elements
    const XmlNode* root() const { return document.children.empty() ? nullptr : &document.children.front(); }
};

// UTF-8 to text; bytes that are not valid UTF-8 are read as Latin-1.
std::wstring decodeText(const std::string& bytes);

// Same results as the original's stream based conversions: leading number is used, 0 if there is none.
int toInt(const std::wstring& text);                            // 0x4bd520 (char), 0x4bd5c0 (wchar_t)
unsigned toUnsigned(const std::wstring& text);                  // 0x4bd660
float toFloat(const std::wstring& text);                        // 0x4bd700 (char), 0x4bd7b0 (wchar_t)
std::vector<float> toFloatList(const std::wstring& text, wchar_t separator = L',');   // 0x41b270, 0x41b560

}  // namespace assets
