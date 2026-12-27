# TicTacToe

[![CI](https://github.com/RaedAddala/TicTacToeClone/actions/workflows/ci.yml/badge.svg?branch=master)](https://github.com/RaedAddala/TicTacToeClone/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/release/RaedAddala/TicTacToeClone)](https://github.com/RaedAddala/TicTacToeClone/releases/latest)
[![License](https://img.shields.io/github/license/RaedAddala/TicTacToeClone)](LICENSE)
![C11](https://img.shields.io/badge/C-11-blue)
![SDL3](https://img.shields.io/badge/SDL-3-blue)
![Platforms](https://img.shields.io/badge/platforms-Windows%20%7C%20macOS%20%7C%20Linux-lightgrey)

A two-player Tic-Tac-Toe written in C. It was [my first programming project](#history).

![A round played with the mouse](docs/gameplay.gif)

The window, the input and the drawing all go through [SDL3](https://www.libsdl.org/), which hides the
differences between operating systems: the same source builds on Windows, macOS and Linux.
[SDL3_ttf](https://github.com/libsdl-org/SDL_ttf) draws the text with [FreeType](https://freetype.org/).

## Download

Get the file for your system from the
[latest release](https://github.com/RaedAddala/TicTacToeClone/releases/latest). There is nothing to install.

| System | File | To play |
| --- | --- | --- |
| Windows 10 or later | `windows-x64.zip`, `windows-arm64.zip` or `windows-x86.zip` | Extract it and open `TicTacToe.exe` |
| macOS 11 or later | `macos-universal.dmg` | Open it and drag TicTacToe to Applications |
| Linux | `linux-x64.AppImage` or `linux-arm64.AppImage` | Allow it to run as a program, then open it |
| Linux | `linux-x64.tar.gz`, `linux-arm64.tar.gz`, `linux-x86.tar.gz` or `linux-armhf.tar.gz` | Extract it and run `bin/TicTacToe` |

The programs are not signed with a paid certificate, so the first start may show a warning:

- **Windows**: choose **More info**, then **Run anyway**.
- **macOS**: close the warning, then choose **Open Anyway** in System Settings, under **Privacy & Security**.

To check that GitHub built a file from this source, run
`gh attestation verify <file> --repo RaedAddala/TicTacToeClone`. `SHA256SUMS` lists the checksums.

## Supported platforms

Every push is analyzed, played by a script on Linux, and then compiled for each of these by
[GitHub Actions](.github/workflows/ci.yml).

| System | x64 | x86 | ARM64 | 32-bit ARM |
| --- | --- | --- | --- | --- |
| Linux | GCC, Clang | GCC | GCC | GCC |
| Windows | Visual C++, clang-cl, MinGW-w64 | Visual C++ | Visual C++ | |
| macOS | Apple Clang | | Apple Clang | |

The Linux packages need glibc 2.34 or newer, for example Ubuntu 22.04 or Debian 12.

## How to play

The game opens on a menu. **Two players** starts a match. The rows below it are options: each click
moves to the next choice, and the game remembers them.

- **First move** is X, O, or each player in turn.
- **Match** is endless, or won by the first player to win 3 or 5 rounds.
- **Sound** and **Animations** are on or off.

In a game:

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
| F11 | Fullscreen | Fullscreen |

## Architecture

| Folder | Work |
| --- | --- |
| `src/core/` | The rules and the state of the program |
| `src/sound/` | The sounds |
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
    libxrandr-dev libxfixes-dev libxss-dev libgl1-mesa-dev \
    libegl1-mesa-dev libwayland-dev libxkbcommon-dev libasound2-dev libpulse-dev
```

The last line is for Wayland and sound. Without it the game still builds, for X11 only and silent.

For other distributions, see the
[SDL Linux notes](https://github.com/libsdl-org/SDL/blob/release-3.4.22/docs/README-linux.md).

On **Windows with Visual C++**, use the x64 Native Tools Command Prompt for VS.
You can also open the project folder directly in Visual Studio.

On **macOS**, install the command line tools with `xcode-select --install`.

On **Windows with MinGW**, make sure `gcc` and [`ninja`](https://ninja-build.org/) are on your `PATH`.

### Build and run

For a Release build on Linux, macOS or Windows with Visual C++, run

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

Run `./dist/bin/TicTacToe` on Linux, `dist\TicTacToe.exe` on Windows or `open dist/TicTacToe.app` on macOS.
To install elsewhere, add `--prefix <folder>` to the install command.
Set `CMAKE_BUILD_PARALLEL_LEVEL` to control how many jobs run at once.

For a Debug build on Linux or MinGW, add `-DCMAKE_BUILD_TYPE=Debug` to the configure command.
With the Visual Studio generator, add `--config Debug` to both the build and install commands.

### Package

Run `cmake --workflow --preset default` to configure, build and create the package in the build directory,
all at once: a ZIP on Windows, a DMG on macOS or a `.tar.gz` on Linux. Use `--preset mingw` with MinGW.

With Docker, this makes the same Linux package as a release, and tries it:

```sh
docker run --rm -v "$PWD:/game" -w /game debian:12 .github/debian-package.sh amd64 linux-x64
```

To publish a release, set the version in `CMakeLists.txt`, commit it, and push a tag with the same number:

```sh
git tag v1.1
git push origin v1.1
```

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

With `clang-tidy` installed, `.github/analyze.sh build` looks for mistakes without running the game. It uses
the headers and the settings of the default build, so configure that one first.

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
