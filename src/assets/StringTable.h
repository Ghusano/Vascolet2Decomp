// The game's texts, assets/data/texts.xml (vtable 0x56ad74, global 0x5abf6c).
#pragma once
#include <map>
#include <string>

class BatStringTable {
public:
    explicit BatStringTable(const std::wstring& path);          // 0x416c90, 0x416e70
    ~BatStringTable();                                          // 0x416d50
    static BatStringTable& instance() { return *current_; }
    static bool exists() { return current_ != nullptr; }

    const std::wstring& text(const std::wstring& key) const;    // 0x416e00: empty text if the key is unknown
    bool contains(const std::wstring& key) const { return texts_.count(key) != 0; }
    size_t size() const { return texts_.size(); }

private:
    std::wstring missingText_;                                  // +0x04: always empty
    std::map<std::wstring, std::wstring> texts_;                // +0x20: the first text of a repeated key wins
    static BatStringTable* current_;
};
