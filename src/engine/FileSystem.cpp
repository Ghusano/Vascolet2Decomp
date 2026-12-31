#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600     // GetFinalPathNameByHandle
#endif
#include "engine/FileSystem.h"
#include <cwchar>
#include <windows.h>
#include <shlobj.h>
#include "engine/Log.h"

namespace bat {

namespace {

std::wstring& gameFolderStorage() {
    static std::wstring folder = L"C:/Program Files (x86)/Vascolet2";
    return folder;
}

bool isAbsolute(const std::wstring& path) {
    return (path.size() > 1 && path[1] == L':') || (!path.empty() && (path[0] == L'/' || path[0] == L'\\'));
}

// Full path with "..", "." and forward slashes worked out. Empty if that fails.
std::wstring normalized(const std::wstring& path) {
    wchar_t buffer[1024];
    const DWORD length = GetFullPathNameW(path.c_str(), 1024, buffer, nullptr);
    if (length == 0 || length >= 1024) return std::wstring();
    std::wstring result(buffer, length);
    while (!result.empty() && result.back() == L'\\') result.pop_back();
    return result;
}

// The folder's real place on disk, with links followed. Empty if it does not exist.
std::wstring realFolder(const std::wstring& folder) {
    HANDLE handle = CreateFileW(folder.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if (handle == INVALID_HANDLE_VALUE) return std::wstring();
    wchar_t buffer[1024];
    const DWORD length = GetFinalPathNameByHandleW(handle, buffer, 1024, 0);
    CloseHandle(handle);
    return length == 0 || length >= 1024 ? std::wstring() : std::wstring(buffer, length);
}

bool isBelow(const std::wstring& path, const std::wstring& folder) {
    return !folder.empty() && path.size() > folder.size() && path[folder.size()] == L'\\' &&
           _wcsnicmp(path.c_str(), folder.c_str(), folder.size()) == 0;
}

}  // namespace

void FileSystem::setGameFolder(const std::wstring& folder) { gameFolderStorage() = folder; }
const std::wstring& FileSystem::gameFolder() { return gameFolderStorage(); }

std::wstring FileSystem::resolve(const std::wstring& path) {
    return isAbsolute(path) ? path : gameFolder() + L"/" + path;
}

bool FileSystem::readFile(const std::wstring& path, std::string& bytes) {
    bytes.clear();
    FILE* file = _wfopen(resolve(path).c_str(), L"rb");
    if (!file) return false;
    char buffer[16384];
    size_t count;
    while ((count = std::fread(buffer, 1, sizeof buffer, file)) > 0) bytes.append(buffer, count);
    std::fclose(file);
    return true;
}

// 0x4c9b20
bool FileSystem::exists(const std::wstring& path) {
    return GetFileAttributesW(resolve(path).c_str()) != INVALID_FILE_ATTRIBUTES;
}

// 0x4c9ac0
const std::wstring& FileSystem::userFolder() {
    static const std::wstring folder = [] {
        wchar_t appData[MAX_PATH] = L"";
        if (FAILED(SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, appData)) || !appData[0]) {
            logWarning(L"No user folder: nothing can be saved");
            return std::wstring();
        }
        std::wstring path = std::wstring(appData) + L"/Vascolet2-Rebuild";
        CreateDirectoryW(path.c_str(), nullptr);
        return path;
    }();
    return folder;
}

// Compares the written path, and then the real place of its parent folder, so that neither ".." nor a link can
// lead out of the user folder.
bool FileSystem::insideUserFolder(const std::wstring& path) {
    const std::wstring root = userFolder().empty() ? std::wstring() : normalized(userFolder());
    const std::wstring full = isAbsolute(path) ? normalized(path) : std::wstring();
    bool inside = isBelow(full, root);
    if (inside) {
        const std::wstring realRoot = realFolder(root);
        const std::wstring realParent = realFolder(full.substr(0, full.find_last_of(L'\\')));
        inside = !realRoot.empty() && !realParent.empty() &&
                 (_wcsicmp(realParent.c_str(), realRoot.c_str()) == 0 || isBelow(realParent, realRoot));
        const DWORD attributes = GetFileAttributesW(full.c_str());
        if (attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_REPARSE_POINT)) inside = false;
    }
    if (!inside) logWarning(L"Refused to write outside the user folder: " + path);
    return inside;
}

// 0x4c9ad0
bool FileSystem::createDirectory(const std::wstring& path) {
    return insideUserFolder(path) && CreateDirectoryW(path.c_str(), nullptr) != 0;
}

// 0x4c9b00
bool FileSystem::deleteFile(const std::wstring& path) {
    return insideUserFolder(path) && DeleteFileW(path.c_str()) != 0;
}

bool FileSystem::writeUserFile(const std::wstring& path, const std::string& bytes) {
    if (!insideUserFolder(path)) return false;
    FILE* file = _wfopen(path.c_str(), L"wb");
    if (!file) {
        logWarning(L"Cannot write " + path);
        return false;
    }
    const bool complete = std::fwrite(bytes.data(), 1, bytes.size(), file) == bytes.size();
    return std::fclose(file) == 0 && complete;
}

}  // namespace bat
