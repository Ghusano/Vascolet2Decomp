# ui: status (src/ui, tests/save_test.cpp)

## Written
- Game (progress, lives, items, unlocked levels, checkpoint, next level, save file), GameOptions.
- Menu widgets: MenuButton, Checkbox, Slider, MenuObjectManager.
- Windows: LevelSelect, Options, Help, Credits, PauseMenu, QuitConfirmDialog. In a level: Hud, Skip.
- Screens, registered in Screens.cpp: LoadingState, MainMenuState, TitleCard, LevelState, GameOverState, WinState,
  EmptyState (and TransitionState, the base of those that fade).

## Save file
Written to `<user folder>/Batovi/Vascolet2/save.sav`, where the user folder is the engine's
%APPDATA%/Vascolet2-Rebuild. If the engine answers an empty folder or %APPDATA% itself, Game neither reads nor writes.
The original's save is therefore not picked up: the rebuild starts with a new game.
Format: 15 lines, listed above Game::saveText().

## Checked
- All files pass tools/check.sh without warnings.
- tests/save_test.cpp was built and run: every check passed (the sample save gives the same 69 bytes; new game; every
  field filled in; save()/load(); finishing a level; game over; %APPDATA% itself is refused). It has its own FileSystem
  that stays inside the temporary folder: never link engine/FileSystem.cpp into it, its userFolder() creates a folder
  in the real %APPDATA%. Linked with the project's Log.cpp. StageConditions.cpp did not exist, so a temporary stand-in
  was used: run the test again with the real one.
  `g++ -std=c++17 -msse2 -mfpmath=sse -DUNICODE -D_UNICODE -Isrc -static tests/save_test.cpp src/ui/Game.cpp
  src/ui/GameOptions.cpp src/engine/Log.cpp src/game/StageConditions.cpp`, then `save_test SAMPLE.SAV TEMP_FOLDER`.
- Menu selection, tried with a scripted keyboard (temporary program, real Entity/DisplayObject/Sprite): first entry
  selected, wrapping both ways (row 22), left/right menus (row 08), selection kept while a window is open (row 04),
  Enter, slider steps and limits.
- Positions: the installed art was put together at the coordinates used here and compared by eye with reference
  shots 02, 03, 07, 12, 21 and 23. They match. For 12, 21 and 23 the art was laid over the shot itself.

## Not checked
- Nothing of this has run inside the game: there was no build.sh, App.cpp or Stage code yet. So fades, music,
  settings taking effect, texts drawn with the game's fonts, opening and closing the windows, and rows 01 and 05 are
  only read from the original code.
- LevelState depends on DrawableGameTileMap::populate, which was only declared at the time.

## Notes
- LoadingState also understands the rebuild's --level option (GlobalConfig::startLevel).
- WinState shows a code of digits and check letters made from the clock, like the original. The rebuild only shows it.
- The fraction comes from a clock of its own, started with the program, not the App's.
- Left out: TestState, the benchmark numbers, the "all levels open" developer switch (off in the released game), the
  menu manager's cursor fields (no visible effect found), and an unused sprite of the Hud (+0x800).
- The boss energy bar is not part of the Hud; Stage draws it.
