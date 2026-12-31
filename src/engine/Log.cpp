#include "engine/Log.h"
#include <cstdio>
#include <windows.h>

namespace bat {

static bool logToStderr = false;

void setLogToStderr(bool on) { logToStderr = on; }

void logWarning(const std::wstring& message) {
    OutputDebugStringW((message + L"\n").c_str());
    if (!logToStderr) return;
    std::string utf8(message.size() * 3 + 1, '\0');
    const int length = WideCharToMultiByte(CP_UTF8, 0, message.c_str(), static_cast<int>(message.size()), &utf8[0],
                                           static_cast<int>(utf8.size()), nullptr, nullptr);
    std::fprintf(stderr, "warning: %.*s\n", length, utf8.c_str());
    std::fflush(stderr);
}

}  // namespace bat
