#include "engine/Random.h"

namespace bat {

unsigned Random::state = 1;

void Random::seed(unsigned value) { state = value; }

int Random::next() {
    state = state * 214013u + 2531011u;
    return static_cast<int>((state >> 16) & 0x7fff);
}

}  // namespace bat
