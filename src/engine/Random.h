// The C runtime's rand() of Visual Studio 2008, written out so that a run can be repeated exactly.
#pragma once

namespace bat {

class Random {
public:
    static constexpr int kMax = 32767;
    static void seed(unsigned value);       // srand, 0x4d561f; called with time(0) at start-up (0x4c8790)
    static int next();                      // rand, 0x4d5631: 0..32767

private:
    static unsigned state;
};

}  // namespace bat
