# The Lion King II: Simba's Pride GameBreak! Revived

*[Italiano](README.it.md)*

[![Support me on Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/xsauroxplayer)

**Il Re Leone II: Il regno di Simba - GameBreak!** (Disney, 1999), the Italian edition, on Windows 10 and 11: four arcade
games with Timon, Pumbaa and the lion cubs. From a folder, with no installation and no disc in the drive.

![Waterfall and games](docs/screenshot.png)

## Play

1. Download `LionKing2-GameBreak-Revived.zip` from the [releases](../../releases) and unzip it anywhere, but not in
   `Program Files` (levels, scores and settings are saved in the folder).
2. Run `SPAGIT.exe`. **Space** skips the films and the instructions.
3. At the waterfall click the sign of a game, choose players, difficulty and level, then **GIOCO**.

| Game | Controls |
| --- | --- |
| Becca Bacca | mouse |
| Caccia (Cub Chase), Conga Longa | arrows |
| Spacca (Paddle Bash) | arrows, **Shift** releases the puck |

With two players the one on the left uses **W A S D**. **Esc** opens the options, **Alt+Enter** switches between full screen and
window. To quit, click the stone arrow on the grass at the waterfall, then **SÌ**. While the cubs are greeting you, the first
click only stops their speech. The game is in Italian.

## What it fixes

The game is the original program, unchanged. It loads our `ddraw.dll` from its own folder, which:

- draws the 640x480, 256-colour picture with Direct3D 11, scaled to the whole screen with the right proportions or in a window,
  without changing the resolution or the colours of the desktop;
- keeps a steady 60 frames per second on any screen;
- answers the registry requests from an ini file: the game finds its data wherever the folder is, and the unlocked levels and
  the controls stay in the game folder, next to the high scores.

The original installer is not needed.

## Settings

`ReLeone2Revived.ini`, next to the game:

| Key | Values |
| --- | --- |
| `[display] mode` | `fullscreen` (default, borderless) or `window` |
| `[display] filter` | `sharp` (default), `smooth` or `nearest` |
| `[display] integer_scale` | `0` (default), `1` = only whole multiples of 640x480 |
| `[display] renderer` | `gpu` (default) or `gdi` |
| `[mouse] capture` | `1` (default) = in full screen the cursor stays inside the picture |
| `[debug] log` | `1` (default) = writes `ddraw_log.txt`, `0` = none, `2` = everything |

The game adds its own sections there: unlocked levels and controls.

## Building

Visual Studio 2022 with the C++ tools, Python 3 and the image of the original disc in `iso\`:

```
build.bat                    :: wrapper\build\ddraw\Release\ddraw.dll
python tools\build.py        :: game\, from the disc image
tools\make_dist.ps1          :: dist\LionKing2-GameBreak-Revived.zip (7-Zip)
```

## Testing

`tools/run_test.sh` runs the game on a hidden desktop, muted (`tools/deskrun.c`), sends it clicks and keys and takes screenshots.
`NOTES.md` has the findings on the program and what has been tested.

## License

The code in this repository is under the MIT license (see `LICENSE`).
The Lion King II: Simba's Pride GameBreak! and its data belong to their rights holders.

## Support

This project is free. If it is useful to you, you can [buy me a coffee on Ko-fi](https://ko-fi.com/xsauroxplayer).
