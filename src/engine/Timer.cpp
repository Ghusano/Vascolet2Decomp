#include "engine/Timer.h"
#include <windows.h>
#include <mmsystem.h>

namespace bat {

Timer::Timer() : startTime(timeGetTime()), lastTime(startTime) {}

// 0x4c9bc0
float Timer::restart() {
    const unsigned long now = timeGetTime();
    const float seconds = static_cast<float>(now - lastTime) * 0.001f;
    lastTime = now;
    return seconds;
}

// 0x4c9c00
float Timer::sinceStart() const { return static_cast<float>(timeGetTime() - startTime) * 0.001f; }

}  // namespace bat
