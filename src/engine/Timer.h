// Clock with millisecond resolution (timeGetTime).
#pragma once

namespace bat {

class Timer {
public:
    Timer();
    float restart();            // 0x4c9bc0: seconds since the last call
    float sinceStart() const;   // 0x4c9c00

private:
    unsigned long startTime;    // +0x04
    unsigned long lastTime;     // +0x08
};

}  // namespace bat
