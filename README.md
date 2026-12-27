# TicTacToe

[![CI](https://github.com/RaedAddala/TicTacToeClone/actions/workflows/ci.yml/badge.svg?branch=master)](https://github.com/RaedAddala/TicTacToeClone/actions/workflows/ci.yml)

A two-player Tic-Tac-Toe written in C. It was [my first programming project](#history).

![A round played with the mouse](docs/gameplay.gif)

The window, the input and the drawing all go through [SDL3](https://www.libsdl.org/), which hides the
differences between operating systems: the same source builds on Linux and on Windows.
[SDL3_ttf](https://github.com/libsdl-org/SDL_ttf) draws the text with [FreeType](https://freetype.org/).

## Supported platforms

Every push is built and started on each of these by [GitHub Actions](.github/workflows/ci.yml).

| System | Compilers |
| --- | --- |
| Linux (Ubuntu 24.04, x64) | GCC, Clang |
| Windows (Server 2025, x64) | Visual C++, MinGW-w64 |

To download a build, open the latest run on the
[Actions page](https://github.com/RaedAddala/TicTacToeClone/actions) and choose a ZIP under *Artifacts*.
GitHub asks you to sign in for this.

## How to play

The game opens on a menu. **Two players** starts a match. The two rows below it are options: each
click moves to the next choice. **First move** is X, O, or each player in turn; **Animations** is
on or off.

- Click an empty cell with the left mouse button to play; the players take turns.
- A faint mark under the pointer shows where the next move lands. The player to move has a glowing
  score card, and the line above the board says whose turn it is.
- To cancel a click, move off the cell or the button before you release.
- When a round is over, a bar crosses the winning line, the other marks fade and the winner's score
  goes up. A draw fades every mark and counts as a draw.
- Click the board or **Play again**, or press Enter or Space, to start the next round. A click on the
  board and the keys are ignored for the first 0.4 seconds, so a double-click doesn't skip the result.
- **Menu** keeps the match: **Continue** goes back to it, and **New match** starts over with the scores at zero.
- You can resize the window. In a wide window the scores move beside the board.

![The menu, and a finished round in a wide window](docs/screenshot.png)

| Key | In the menu | In a game |
| --- | --- | --- |
| Arrow keys | Up and Down choose a row, Left and Right change its option | Move the cell cursor |
| Enter or Space | Start or continue, or change the chosen option | Play on the cursor's cell |
| R | | Restart the round |
| Esc | Quit | Back to the menu |

## Architecture

| Folder | Work |
| --- | --- |
| `src/core/` | The rules and the state of the program |
| `src/draw/` | The window, shapes and text |
| `src/ui/` | Where things are, and the mouse and keyboard |
| `src/screens/` | What the menu and the game look like |
| `src/Main.c` | Start-up and the loop, which sleeps while nothing moves |

[ARCHITECTURE.md](ARCHITECTURE.md) explains each source file, starting from the ones that depend
on nothing and ending at `main`.

## Build

You need [CMake](https://cmake.org/download/) 3.28 or newer, [Git](https://git-scm.com/) and a C11 compiler.
The first configure downloads SDL 3.4.22 and SDL_ttf 3.2.2 with its own FreeType.
All of them are linked statically and the font is inside the executable, so the game is a single file.

### Platform setup

On **Linux**, install the development files for your window system.
On Debian or Ubuntu, run

```sh
sudo apt install build-essential cmake git libx11-dev libxext-dev libxcursor-dev libxi-dev \
    libxrandr-dev libxfixes-dev libxss-dev libgl1-mesa-dev
```

For other distributions, see the
[SDL Linux notes](https://github.com/libsdl-org/SDL/blob/release-3.4.22/docs/README-linux.md).

On **Windows with Visual C++**, use the x64 Native Tools Command Prompt for VS.
You can also open the project folder directly in Visual Studio.

On **Windows with MinGW**, make sure `gcc` and [`ninja`](https://ninja-build.org/) are on your `PATH`.

### Build and run

For a Release build on Linux or Windows with Visual C++, run

```sh
cmake --preset default
cmake --build --preset default
cmake --install build
```

For MinGW, use a separate build directory so you can switch compilers without clearing the cache.

```bat
cmake --preset mingw
cmake --build --preset mingw
cmake --install build-mingw
```

Run `./dist/bin/TicTacToe` on Linux or `dist\bin\TicTacToe.exe` on Windows.
To install elsewhere, add `--prefix <folder>` to the install command.
Set `CMAKE_BUILD_PARALLEL_LEVEL` to control how many jobs run at once.

For a Debug build on Linux or MinGW, add `-DCMAKE_BUILD_TYPE=Debug` to the configure command.
With the Visual Studio generator, add `--config Debug` to both the build and install commands.

### Package

Run `cmake --workflow --preset default` to configure, build and create `TicTacToe-1.0-<system>.zip` in the
build directory, all at once. Use `--preset mingw` with MinGW.

### Check for errors

On Linux, this Debug build stops at the first memory error or undefined behaviour while you play:

```sh
cmake --preset sanitize
cmake --build --preset sanitize
./build-sanitize/TicTacToe
```

`.github/play.sh` plays it by itself, as CI does. It needs `xvfb` and `xdotool`:

```sh
xvfb-run -a -s "-screen 0 1600x1200x24" .github/play.sh build-sanitize/TicTacToe
```

Add `-DWARNINGS_AS_ERRORS=ON` to any configure command to stop the build on a compiler warning in the
game's own code, as CI does.

## History

I wrote the first version in March 2022, as my first programming project. In December 2026 I came back
to it: I reorganised the code, redesigned the interface and added these automatic checks. The original
commits are still in the [history](https://github.com/RaedAddala/TicTacToeClone/commits/master), so you
can compare where it started with where it is now.

## License

The game is under the [MIT License](LICENSE).

## Credits

The font is [Oxanium](https://github.com/sevmeyer/oxanium), under the SIL Open Font License in
`assets/OFL.txt`; the licence is installed next to the game. Portions of this software are
copyright The FreeType Project (<https://freetype.org>). All rights reserved.
