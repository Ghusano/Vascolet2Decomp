# src/assets: state of the work

All ten .cpp files compile without warnings (`-O2 -Wall`). They have not been linked with the real engine, because it had
only headers when this was written.

## Done (address -> name)
| File | Original |
|---|---|
| Xml | Own reader, replaces the original's XML libraries. Text to number: 4bd520, 4bd5c0, 4bd660, 4bd700, 4bd7b0 |
| ImageLibrary | 41a9c0/41ab10 constructor, 41aa50 destructor, 41ef20 `image`, 41c170 `load`, 46ea10 `library` |
| Animation | 41d3e0/41d860 `AnimLibrary::load`; AnimationPlayer 41c320, 41c3b0, 41c430 `update`, 41c4a0 `advance`, 41c650, 41c6a0 `setAnimation`, 41c6f0 `changeAnimation`, 41c770, 41c7e0; SpriteAnim 41e5f0, 41e6b0, 41e850 `draw`, 41eb20 `setPlayer`, 41ebd0, 41ec60 |
| AssetSets | 46fee0/470110/471510 XMLAssetsParser, 479cc0 ImageLibraryAssets, 476440 AnimLibraryAssets, 479a50 GeneralAssets, 47cc70 MenuAssets, 47ca70 LoadingAssets, 47bbc0/47bdc0 LevelAssets, 47c8d0 `remove` |
| Fonts | 413390/413610 FontMetrics, 4117f0/411c80 BatFont, 411ae0, 411b70, 411bf0, 411c10, 411c30, 411c50, 411c60; 4793e0/4796d0 FontLibrary |
| StringTable | 416c90, 416d50, 416e00, 416e70, 4171e0 |
| AudioLibrary | 415440, 415570, 415680, 415770, 415a00, 415c70, 415d90, 415e10, 415e90; 4647c0 the 33 effects |
| Controller | 418c20, 418e60, 418ee0, 418fc0, 419010, 4192a0, 419360, 419420, 419540; 41a8d0; 464e90 key bindings; 46b300 |
| Events | 401b50, 401c70, 401db0, 402080 (without the debug parts) |
| CharacterDefs | 4a7b60 defaults; table 4a63e0 (`$AutoCamera`), 465a10 and 4692c0 (80 rows) |

The tables (pictures, animations, sounds, key bindings, characters) were captured by running the original's own
functions in the emulator. The picture, animation and character tables were then generated from that; sounds and
key bindings were typed from the captured rows.

## Tested
`tests/assets_test.cpp` was built and run against the installed game: 761 checks, 0 failed, no missing files, no
rectangle outside its picture. The engine is replaced by stand-ins inside the test (pictures decoded with GDI+, sounds
only recorded, keys simulated).
Counts: 61 character sheets with 777 pictures; 56 animation libraries with 168 animations and 733 frames; 4 general
pictures; 8 menu sheets; 5 fonts of 113 letters; 117 texts; 33 effects (found, and start like Ogg files);
81 characters; 5 tile sets of 512 tiles.
- All 777 pictures and 168 animations equal what an independent reader (Python) gets from the same files.
- AnimationPlayer: 120 random animations, 7200 steps, some backwards: frame, previous frame, playing, finished, time
  and duration are bit for bit the same as 41c4a0/41c6a0 run in the emulator. Flag copying was left out of that run.

Build (about 10 objects, one at a time): compile `src/assets/*.cpp` except Events.cpp plus the test with the flags of
the Makefile, `-DUNICODE -D_UNICODE -Isrc`, and link with `-static -lgdiplus -lole32 -lgdi32`.

## Not tested
- Anything on screen, audible or typed on a real keyboard; nothing was compared with the running original.
- Events.cpp only compiles; it was never run.
- `changeAnimation`, flag queries, fonts, SpriteAnim positions, controllers, audio and tile classes were not compared with
  the emulator, only read from the code. Animation flags were compared as data.
- `setMusic`/`playMusic` with a real music file, and `unloadMusic` with music loaded.
- The CELL, CELL_COUNT and CUSTOM modes of XMLAssetsParser: the game's only file uses SINGLE.

## Differences on purpose
- Unknown sheet, animation library or button names: the original follows an invalid iterator (crash). Here a warning is
  logged and nothing is returned. The texts "Image library not found", "Animation library not found", "Image not found"
  and those about damaged files are ours.
- SpriteAnim stops when a frame has more sprites than were created by `setPlayer`; the original would crash.
- GameSoundManager (4163a0) is not rebuilt: the original creates and destroys it but nothing uses it.
- Debug, DebugVisualizer (46b390, 46b540), slow motion on key 1 and the debug positions are not rebuilt: they are off in
  the released game. The "debug" controller exists, as the decoy the original uses.

## Uncertain
- `CharacterDef::unknownB0` and `unknownB8`: no reader was found.
- `sleepMarginBottom` appears never to be read. The meaning of the size and margin fields was worked out from the
  physics and activity code; the numbers themselves are exact.
- RedDoor, GreenDoor, BlueDoor and SkullDoor use one picture with an empty name. It is in the game's data; like the
  original, SpriteAnim skips it.
- `GameFont` names are ours; only the numbers 0..4 come from the original.
