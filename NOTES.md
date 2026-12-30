# The Lion King II: Simba's Pride GameBreak!: technical notes

Disney Interactive Victoria, 1999. Italian disc "Il Re Leone II: Il regno di Simba - GameBreak!", a 2008 reissue of the
1999 files with a newer installer.

## Disc

- One MODE1/2352 track, 160,804 sectors, no audio tracks. `tools/bin2iso.py` turns it into an ISO. 2135 files, 326 MB.
- `setup/Game`: `SPAGIT.exe`, `Mss32.dll` (Miles), `Smackw32.dll` (Smacker). `ScenesIT` (269 MB): all the data, loose files.
  `data1.cab` holds only the installer's parts. So no installer needs to run: exe, two DLLs and `ScenesIT` are the game.
- `lionkingITfix.sdb`: Disney's own compatibility fix for XP, it runs `SPAGIT.exe` with the "Win98" layer.
- Only Italian. The exe is specific to the language (`SPAGIT`, texts in its resources).

## Game (`SPAGIT.exe`, PE time 0x36ca0508, 1999-02-16, base 0x400000, not packed, no copy protection)

- Four games: Cub Chase (`CUB`), Conga Longa (`Conga`), Paddle Bash (`Paddle`), Swampberry (`Swamp`), one or two players, plus
  `Intro`, `Menu`, `Nav`, `Global`. 43 Smacker films (640x480 at 10 fps, a few small ones in `Nav`). Levels are text files in
  `*.pod` archives.
- DirectDraw 2, 640x480x8, exclusive full screen (`FUN_0046ba00`). `Engine\Debug\Fullscreen` = 0 gives a window instead.
- DirectInput (keyboard, mouse, joystick), Miles for sounds and music, Smacker for the films (sound through Miles).
- One instance only (mutex `McDuck`).
- The start measures `WaitForVerticalBlank` five times and keeps the shortest frame time (`FUN_0041db60`): check the speed with
  screens over 60 Hz.

## Registry: `HKLM\Software\Disney Interactive\SPAGIT`

- `InstallType` (`CD`, `Recommended`, `Maximum`), `Paths\Local`, `CD`, `LocalCD`, `Global`: all needed, the game gives up if one is
  missing. `CD` and `Global` normally point to the CD drive; the installer can also put them on the hard disk (`Maximum`).
  There is no check of the drive type.
- `Conga|Cub|Paddle|Swamp`: `HighestLevelUnlocked`, `NumBonusLevels`, `PlayerLeftDevice`, `PlayerRightDevice` (DWORD).
- `FUN_0046af40` writes them through a key opened with 0x20019 (KEY_READ). Windows 95/98 ignores the access rights, NT-based
  Windows refuses the write: unlocked levels and chosen controls are never saved. (Read in the code, not yet tried.)
- Developers' values: `Debug\CheatsOn`, `FirstScene`, `RecordingEnabled`, `Cub Chase\AutoPlay`...
- `HiScores.sav` goes in `Paths\Local`.

## Route

Unchanged `SPAGIT.exe` plus our `ddraw.dll` (`wrapper/`, from the Toto Sapore port): DirectDraw 640x480x8 on Direct3D 11 (gdi as
a fallback), registry answered from `ReLeone2Revived.ini` (`registry.c`: paths computed from the game folder, defaults for each game,
writes go to the ini), DirectInput passed through. `WaitForVerticalBlank` is paced at a steady 60 Hz whatever the screen.

- `game/` is built by `tools/build.py` from the image in `iso/`; `build.bat` builds the DLL and copies it there.
- Why the original loses its saves: it only writes a registry value that already exists (`0046af40`). Ours always exist.
- DirectInput 5 does not start in a low-integrity process (0x80004005, then the game crashes): tests need `DESKRUN_MEDIUM=1`.
- The game allows one instance (mutex "McDuck"); in tests the name gets the process id, so tests can run in parallel.

The signs say Spacca (Paddle Bash), Caccia (Cub Chase), Becca Bacca (Swamp in the code) and Conga Longa.

## How it behaves (original, not faults)

- Waterfall: a click while the cubs greet the player only stops the speech; the next one chooses.
- Controls screen: Becca Bacca takes mouse or gamepad, Cub Chase and Conga keyboard or gamepad; the others stay grey.
- "Guida" replays the demonstration. The credits dissolve from page to page.
- After "SI" to quit the cubs finish their animation and a goodbye film plays (a key or click skips it).
- Esc during the presentation of a game does nothing.

## Hidden tests passed (2026-12-30, muted)

Films, menu, the four games started and played, the Esc menu, controls saved, level 2 of Cub Chase unlocked, saved and offered
again after a restart, a high score with a typed name saved in `HiScores.sav`, quit, close, Alt+Enter, window, gdi, 60 fps.
Then a short run on a real screen with sound and real input (about a minute, Paddle Bash), closed normally.
Not tested: gamepads, two players, "Riavvia", levels after the second.
Useful: `[Debug/Cub Chase] AutoPlay=1` (with a backslash) in the ini makes Cub Chase play itself.
