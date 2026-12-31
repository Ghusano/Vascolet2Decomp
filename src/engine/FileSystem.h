// Files: the installed game folder (read only) and the user's folder for saves.
#pragma once
#include <string>

namespace bat {

// 0x4c99a0. The original opens files relative to the current folder; here they are looked up in the game folder.
class FileSystem {
public:
    static void setGameFolder(const std::wstring& folder);      // --game; default C:/Program Files (x86)/Vascolet2
    static const std::wstring& gameFolder();

    // "assets/x.png" -> full path. Absolute paths are returned unchanged.
    static std::wstring resolve(const std::wstring& relativePath);

    // Whole file, binary. False if it is missing.
    static bool readFile(const std::wstring& path, std::string& bytes);
    static bool exists(const std::wstring& path);               // 0x4c9b20

    // %APPDATA%/Vascolet2-Rebuild, created on first use (0x4c9ac0; the original answers %APPDATA% itself and the
    // game adds "Batovi/Vascolet2"). The two functions below refuse to touch anything outside this folder.
    static const std::wstring& userFolder();
    static bool createDirectory(const std::wstring& path);      // 0x4c9ad0
    static bool deleteFile(const std::wstring& path);           // 0x4c9b00
    static bool writeUserFile(const std::wstring& path, const std::string& bytes);

private:
    static bool insideUserFolder(const std::wstring& path);
};

}  // namespace bat
