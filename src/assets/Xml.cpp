#include "assets/Xml.h"

#include <cstdlib>
#include <cwctype>
#include <sstream>

#include "engine/FileSystem.h"
#include "engine/Log.h"

namespace assets {

namespace {

bool isSpace(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

void appendCodePoint(std::wstring& out, unsigned long code) {
    if (code > 0xffff && code <= 0x10ffff) {
        code -= 0x10000;
        out += static_cast<wchar_t>(0xd800 + (code >> 10));
        out += static_cast<wchar_t>(0xdc00 + (code & 0x3ff));
    } else if (code <= 0xffff) {
        out += static_cast<wchar_t>(code);
    }
}

// Replaces &amp; and friends. Unknown entities stay as they are.
std::wstring decodeEntities(const std::wstring& text) {
    std::wstring out;
    out.reserve(text.size());
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] != L'&') { out += text[i]; continue; }
        const size_t end = text.find(L';', i);
        if (end == std::wstring::npos || end - i > 10) { out += text[i]; continue; }
        const std::wstring entity = text.substr(i + 1, end - i - 1);
        if (entity == L"amp") out += L'&';
        else if (entity == L"lt") out += L'<';
        else if (entity == L"gt") out += L'>';
        else if (entity == L"quot") out += L'"';
        else if (entity == L"apos") out += L'\'';
        else if (entity.size() > 1 && entity[0] == L'#') {
            const bool hex = entity[1] == L'x' || entity[1] == L'X';
            appendCodePoint(out, std::wcstoul(entity.c_str() + (hex ? 2 : 1), nullptr, hex ? 16 : 10));
        } else { out += text[i]; continue; }
        i = end;
    }
    return out;
}

class Parser {
public:
    explicit Parser(const std::string& bytes) : s_(bytes) {}

    // Reads everything into `document`; false if the file ends or breaks in the middle of something.
    bool run(XmlNode& document) {
        if (s_.compare(0, 3, "\xEF\xBB\xBF") == 0) pos_ = 3;
        std::vector<XmlNode*> open{&document};
        std::string pending;
        auto flushText = [&] {
            if (open.size() > 1 && !pending.empty()) open.back()->text += decodeEntities(decodeText(pending));
            pending.clear();
        };
        while (pos_ < s_.size()) {
            if (s_[pos_] != '<') { pending += s_[pos_++]; continue; }
            if (startsWith("<!--")) { if (!skipPast("-->")) return false; continue; }
            if (startsWith("<![CDATA[")) {
                flushText();
                const size_t begin = pos_ + 9, end = s_.find("]]>", begin);
                if (end == std::string::npos) return false;
                if (open.size() > 1) open.back()->text += decodeText(s_.substr(begin, end - begin));
                pos_ = end + 3;
                continue;
            }
            flushText();
            if (startsWith("<?")) { if (!skipPast("?>")) return false; continue; }
            if (startsWith("<!")) { if (!skipPast(">")) return false; continue; }
            if (startsWith("</")) {
                if (!skipPast(">")) return false;
                if (open.size() > 1) open.pop_back();
                continue;
            }
            ++pos_;
            XmlNode node;
            node.name = decodeText(readName());
            bool closed = false;
            if (node.name.empty() || !readAttributes(node, closed)) return false;
            open.back()->children.push_back(std::move(node));
            if (!closed) open.push_back(&open.back()->children.back());
        }
        return open.size() == 1;
    }

private:
    bool startsWith(const char* text) const { return s_.compare(pos_, std::char_traits<char>::length(text), text) == 0; }
    bool skipPast(const char* text) {
        const size_t found = s_.find(text, pos_);
        if (found == std::string::npos) { pos_ = s_.size(); return false; }
        pos_ = found + std::char_traits<char>::length(text);
        return true;
    }
    void skipSpaces() { while (pos_ < s_.size() && isSpace(s_[pos_])) ++pos_; }
    std::string readName() {
        const size_t begin = pos_;
        while (pos_ < s_.size() && !isSpace(s_[pos_]) && s_[pos_] != '=' && s_[pos_] != '>' && s_[pos_] != '/' &&
               s_[pos_] != '<')
            ++pos_;
        return s_.substr(begin, pos_ - begin);
    }
    bool readAttributes(XmlNode& node, bool& closed) {
        for (;;) {
            skipSpaces();
            if (pos_ >= s_.size()) return false;
            if (s_[pos_] == '>') { ++pos_; return true; }
            if (s_[pos_] == '/') { ++pos_; if (pos_ < s_.size() && s_[pos_] == '>') { ++pos_; closed = true; return true; } continue; }
            const std::string name = readName();
            if (name.empty()) return false;
            skipSpaces();
            std::wstring value;
            if (pos_ < s_.size() && s_[pos_] == '=') {
                ++pos_;
                skipSpaces();
                if (pos_ >= s_.size()) return false;
                const char quote = s_[pos_];
                if (quote == '"' || quote == '\'') {
                    const size_t end = s_.find(quote, pos_ + 1);
                    if (end == std::string::npos) return false;
                    value = decodeEntities(decodeText(s_.substr(pos_ + 1, end - pos_ - 1)));
                    pos_ = end + 1;
                } else {
                    value = decodeEntities(decodeText(readName()));
                }
            }
            node.attributes.emplace_back(decodeText(name), std::move(value));
        }
    }

    const std::string& s_;
    size_t pos_ = 0;
};

template <class T>
T firstNumber(const std::wstring& text) {
    std::wistringstream stream(text);
    T value = 0;
    if (!(stream >> value)) return 0;
    return value;
}

}  // namespace

std::wstring decodeText(const std::string& bytes) {
    std::wstring out;
    out.reserve(bytes.size());
    for (size_t i = 0; i < bytes.size();) {
        const unsigned char first = static_cast<unsigned char>(bytes[i]);
        const int extra = first >= 0xf0 && first < 0xf5 ? 3 : first >= 0xe0 && first < 0xf0 ? 2 : first >= 0xc2 && first < 0xe0 ? 1 : 0;
        bool valid = extra > 0 && i + extra < bytes.size();
        unsigned long code = extra == 3 ? first & 0x07 : extra == 2 ? first & 0x0f : first & 0x1f;
        for (int k = 1; valid && k <= extra; ++k) {
            const unsigned char next = static_cast<unsigned char>(bytes[i + k]);
            if ((next & 0xc0) != 0x80) valid = false;
            code = (code << 6) | (next & 0x3f);
        }
        if (!valid) {
            out += static_cast<wchar_t>(first);     // plain ASCII, or a Latin-1 byte
            ++i;
        } else {
            appendCodePoint(out, code);
            i += extra + 1;
        }
    }
    return out;
}

int toInt(const std::wstring& text) { return firstNumber<int>(text); }
unsigned toUnsigned(const std::wstring& text) { return firstNumber<unsigned>(text); }
float toFloat(const std::wstring& text) { return firstNumber<float>(text); }

std::vector<float> toFloatList(const std::wstring& text, wchar_t separator) {
    std::vector<float> values;
    std::wistringstream stream(text);
    std::wstring part;
    while (std::getline(stream, part, separator)) values.push_back(toFloat(part));
    return values;
}

const std::wstring* XmlNode::findAttribute(const std::wstring& attribute) const {
    for (const auto& entry : attributes)
        if (entry.first == attribute) return &entry.second;
    return nullptr;
}

std::wstring XmlNode::attribute(const std::wstring& attribute, const std::wstring& fallback) const {
    const std::wstring* value = findAttribute(attribute);
    return value ? *value : fallback;
}

int XmlNode::intAttribute(const std::wstring& attribute, int fallback) const {
    const std::wstring* value = findAttribute(attribute);
    return value ? toInt(*value) : fallback;
}

float XmlNode::floatAttribute(const std::wstring& attribute, float fallback) const {
    const std::wstring* value = findAttribute(attribute);
    return value ? toFloat(*value) : fallback;
}

const XmlNode* XmlNode::child(const std::wstring& childName) const {
    for (const XmlNode& node : children)
        if (node.name == childName) return &node;
    return nullptr;
}

std::vector<const XmlNode*> XmlNode::childrenNamed(const std::wstring& childName) const {
    std::vector<const XmlNode*> found;
    for (const XmlNode& node : children)
        if (node.name == childName) found.push_back(&node);
    return found;
}

std::vector<const XmlNode*> XmlNode::select(const std::wstring& path) const {
    std::vector<const XmlNode*> level{this};
    std::wistringstream parts(path);
    std::wstring part;
    while (std::getline(parts, part, L'/')) {
        if (part.empty()) continue;
        std::vector<const XmlNode*> next;
        for (const XmlNode* node : level)
            for (const XmlNode* match : node->childrenNamed(part)) next.push_back(match);
        level = std::move(next);
    }
    return level;
}

bool XmlDocument::load(const std::wstring& relativePath) {
    document = XmlNode();
    std::string bytes;
    if (!bat::FileSystem::readFile(relativePath, bytes)) {
        bat::logWarning(L"Cannot open xml file: " + relativePath);
        return false;
    }
    if (!parse(bytes)) bat::logWarning(L"Damaged xml file: " + relativePath);
    return root() != nullptr;
}

bool XmlDocument::parse(const std::string& bytes) {
    document = XmlNode();
    return Parser(bytes).run(document) && root() != nullptr;
}

}  // namespace assets
