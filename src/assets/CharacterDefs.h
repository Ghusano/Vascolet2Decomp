// The table of character types: which pictures, animations and behaviour each one uses.
#pragma once
#include <string>
#include <vector>

// 0x100 bytes; defaults from 0x4a7b60.
struct CharacterDef {
    std::wstring name;                  // +0x00: type name used by maps, scripts and CharacterFactory
    std::wstring imageLibrary;          // +0x1c: key in ImageLibraryAssets
    std::wstring animLibrary;           // +0x38: key in AnimLibraryAssets
    std::wstring persistentState;       // +0x54: state that runs all the time next to the current one, may be empty
    std::wstring dictionary;            // +0x70: script dictionary (state names -> states)
    bool alwaysActive = false;          // +0x8c: runs even far away from the camera
    bool staysRemoved = false;          // +0x8d: once removed it does not come back when its place is seen again
    std::wstring firstState;            // +0x90: used when the creator does not name a state
    float gravity = 0.0f;               // +0xac: pixels per second squared
    float unknownB0 = 1.0f;             // +0xb0: 1, or 0 for some cutscene actors; no reader found
    int maxEnergy = 1;                  // +0xb4: starting and highest energy (999999 = never dies by damage)
    std::wstring unknownB8;             // +0xb8: empty in every row
    int halfWidth = 16;                 // +0xd4: collision box: x - halfWidth .. x + halfWidth
    int feetHalfWidth = 12;             // +0xd8: half width used against floors and ceilings (physics +0x64)
    int height = 32;                    // +0xdc: collision box: y - height .. y
    // Activity area: how far outside the screen the character wakes up...
    int activeMarginX = 16;             // +0xe0
    int activeMarginTop = 64;           // +0xe4
    int activeMarginBottom = 0;         // +0xe8
    // ... and how much further it may go before it sleeps again. See 0x491bc0 (stay) and 0x491d10 (wake).
    int sleepMarginX = 128;             // +0xec
    int sleepMarginTop = 256;           // +0xf0
    int sleepMarginBottom = 256;        // +0xf4: the original never reads it
    int amount = 1;                     // +0xf8: 1 in every row; copied to GameSubject +0x4a8 (items: how many)
    float depth = 0.0f;                 // +0xfc: drawing depth (DisplayObject +0x84)
};

// All types in the order the original defines them: "$AutoCamera" (0x4a63e0), then 0x465a10 and 0x4692c0.
const std::vector<CharacterDef>& characterDefs();
const CharacterDef* findCharacterDef(const std::wstring& name);     // nullptr if unknown
