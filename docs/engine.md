# Engine (src/engine, src/main.cpp)

Range 0x4b7ba0-0x4d1930, plus WinMain 0x41f070 and the settings 0x401000-0x401950. Every function carries its original
address in a comment, so `grep -rn 0x4c8fd0 src/engine` finds it. This file lists the files, not every function.

## Building and running

- `bash build.sh` -> `build/vascolet2.exe`; `bash build.sh demo`; `bash build.sh test`. Two jobs, only changed files.
- Options (off by default): `--game DIR`, `--state NAME`, `--level NAME`, `--fixed DT`, `--input FILE`,
  `--shots DIR N,N,..` (the folder must exist), `--quit-after N`, `--seed N`, `--mute`, `--log` (warnings on stderr).
- Input file: one `STEP down|up KEYNAME` per line, `#` starts a comment, key names are in Keyboard.cpp.
- `--fixed`, `--shots`, `--input` and `--quit-after` keep the game running without the focus and ignore the mouse; the
  first three also ignore the real keyboard. A normal run pauses without the focus, like the original.

## Files

| File | Original |
|---|---|
| App, AppState, AppStateEvent | main loop 0x4b9690, step 0x4b98b0, screens 0x4b94b0-0x4b9b30, fade 0x4c78c0, draw 0x4b9c60, device 0x4b9e20/0x4b9ea0, pause 0x4b9f10 |
| Entity, Events | 0x4b7ba0-0x4b8d80 |
| DisplayObject, Sprite, Shape, TextSprite | 0x4c4120, 0x4c4cf0, 0x4c76f0, 0x4c54c0 and 0x4c8d00 |
| ImageMap, Texture, Font | 0x4ba890, 0x4ceb20-0x4cf910, interface 0x56aabc |
| Renderer, Display | 0x4ca870-0x4cb6e0 and 0x4ba4a0, 0x4c9c30-0x4ca6d0 |
| Keyboard, Mouse | 0x4cb800-0x4cbb90, 0x4cbd30-0x4cc030 and 0x4c79e0-0x4c7bf0 |
| Audio | 0x4cc0c0-0x4cc600, 0x4cf920-0x4cfee0, 0x4c3b70-0x4c4070 |
| MathUtil, Motion, Random, Timer, Camera, FileSystem, Settings | 0x4ba0d0-0x4bb0d0 and 0x4c8380-0x4c85f0, 0x4c6d90, 0x4d561f, 0x4c9bc0, 0x5ac0bc, 0x4c99a0, 0x401420 |
| TestHooks, Log | rebuild only |

0x4bb020, first taken for a random generator, only creates a table of mathematical constants. The random numbers are
the C library's rand(), seeded with the time (`--seed` replaces that).

## Deliberate differences

- Saves: the root is `%APPDATA%/Vascolet2-Rebuild`. FileSystem refuses to create, write or delete anything outside it,
  also through `..` or a linked folder.
- Files are looked up in the installed game's folder instead of the current one. Icon and libvorbisfile.dll also come
  from there at run time.
- If OpenAL has no device called "Generic Software" the default device is used; the original would stay silent.
- Own window class and mutex name, so original and rebuild can run side by side.
- D3DCREATE_FPU_PRESERVE is set. The original's x87 unit runs in float precision; the rebuild uses SSE floats, so the
  last digit of a calculation can differ.

## Not rebuilt

- Particle effects (0x4c7e70): nothing in the program ever creates one.
- Benchmark display and debug console: switched off in the released game.
- Entity vtable slots 10-18: empty and never overridden. queueEvent() is ours: no original function that schedules an
  entity message was found.
- Texture palette replacement (0x4ced70): read, not written; no user was looked for.

## Tested

- `build.sh test`: refused writes (11 paths, among them %APPDATA%/Batovi and the game folder), allowed writes, random
  numbers, transforms, motion, key codes; with real files at volume 0: decoding, play, pause, resume, end, 8-channel
  limit, fade.
- Demo: picture with scale, rotation, colour and alpha; Alt+Enter to 1920x1080 and back (picture identical
  afterwards); real-time run; closing the window while running and while paused.
- Whole game: loading screen, menu, help popup, and 900 steps of level1 with scripted keys. Two such runs gave
  identical pictures.

## Not tested

- Nothing was compared with the running original: neither pictures nor timing.
- Sound was never listened to. Mouse, minimizing, dragging the window, stretched picture, display mode change, a lost
  device other than by Alt+Enter, Shape lines, and a link inside the user folder.
- The 90% window size on small screens: its rounding is uncertain (0x4baff0 was not read).

## Running the tests from a packaged (MSIX) app

Such an app redirects new folders in %APPDATA% to a private copy. If %APPDATA%/Vascolet2-Rebuild already exists, three
write checks of `build.sh test` then fail, because the folders really are in two places. Run the tests in a normal
terminal instead.
