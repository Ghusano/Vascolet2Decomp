// Switches for comparing the rebuild with the original. Not part of the original; everything is off by default.
#pragma once
#include <string>

struct IDirect3DDevice9;

namespace bat {

struct AppSettings;

namespace testhooks {

// Reads the command line and changes the settings accordingly. False (with a message) if it is wrong.
//   --game DIR        installed game                 --shots DIR N,N,..  save the picture after these steps as PNG
//   --fixed DT        constant step instead of time  --input FILE        scripted keys: "STEP down|up KEYNAME"
//   --state NAME      first screen                   --level NAME        GlobalConfig::startLevel
//   --quit-after N    stop after N steps             --mute  --seed N  --log
// With --fixed, --shots, --input or --quit-after the real mouse is ignored and losing the focus does not pause the
// game; with the first three the real keyboard is ignored too.
// Steps count from 1. A key "down" at step N is seen by the game during step N.
bool parseCommandLine(AppSettings& settings);

bool muted();
bool ignoresFocus();
bool scriptsKeyboard();                         // the real keyboard is ignored
bool chooseSeed(unsigned& seed);

void beginStep();                               // App::step starts
void applyKeys(unsigned char keys[256]);        // Keyboard::update
bool finished();                                // checked after every picture: --quit-after was reached
void beforePresent(IDirect3DDevice9* device);   // the picture is complete

}  // namespace testhooks
}  // namespace bat
