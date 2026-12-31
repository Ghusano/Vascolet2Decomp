// Warnings. The original shows them in a console that is switched off in the released game.
#pragma once
#include <string>

namespace bat {
void logWarning(const std::wstring& message);   // debugger output; also stderr with --log
void setLogToStderr(bool on);
}
