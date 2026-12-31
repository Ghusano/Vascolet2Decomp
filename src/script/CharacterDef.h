// Where a character is placed in a level. (The fixed description of a type is in assets/CharacterDefs.h.)
#pragma once
#include <string>
#include "assets/CharacterDefs.h"

struct SpawnInfo {                          // constructor 0x4a7e50, lives at GameSubject+0x694
    std::wstring name = L"N/A";             // +0x00
    float x = 0.0f, y = 0.0f;               // +0x1c, +0x20
    std::wstring firstState;                // +0x24: may be empty
    std::wstring persistentState;           // +0x40: may be empty
    int consumeItemsMode = 3;               // +0x5c
    int facing = 1;                         // +0x60
};
