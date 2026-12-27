# Architecture

The game is one executable. Its sources are in five folders under `src/`, one per kind of work,
plus `Main.c`. A file is included by its path from `src/`, for example `#include "core/App.h"`.

```text
src/
  core/      what is happening: the rules and the state of the program
  sound/     how to play a sound
  draw/      how to paint: the window, shapes and text
  ui/        where things are and how the player reaches them
  screens/   what is painted: the menu and the game
  Main.c     start-up and the loop
```

A folder only uses the folders listed before it in this table, so this document can be read
from top to bottom. `core/` and `draw/` use no other folder.

| Folder | Uses |
| --- | --- |
| `core/` | nothing |
| `sound/` | `core/` |
| `draw/` | nothing |
| `ui/` | `core/` |
| `screens/` | `core/`, `ui/`, `draw/` |
| `Main.c` | all five |

Inside each section below, the files are also in dependency order.

## 1. `src/core/`: rules and state

Nothing here draws or reads an event.

### `Game.h`, `Game.c`: the rules

Depends on nothing, not even SDL.

- `Game` holds the nine cells, whose turn it is, the state (playing, won, tie) and the winner.
- `GameInit` empties the board. `GamePlay` puts the current player's mark on a cell, refuses a
  move that is not allowed, and then looks for a win or a tie.
- After a win, `win_lines` says which of the eight `LINES` are complete and `win_cells` which
  cells are on them. A single move can complete two lines.

### `Options.h`, `Options.c`: the choices of the menu

Depends on nothing in the project.

`Options` holds the four options. `OptionsLoad` reads them from `options.txt` in the user's folder
for application data, and uses the default for anything missing or impossible. `OptionsSave` runs
each time one changes.

### `App.h`, `App.c`: what the program is doing

Uses `Game` and `Options`.

`App` is the whole state of the program besides the window:

- the screen that is showing (menu or game) and the options of the menu;
- `cue`, the sound that the last change asks for;
- the match: whether one is under way, the current `Game`, the scores and who started the round;
- `focus`, the widget under the mouse or chosen with the arrow keys, and `pressed`, the widget
  the mouse button went down on;
- the times at which each animation started.

`Widget` names everything that can be clicked: the nine cells, the buttons and the menu rows.
`AppActivate(app, widget)` is the one place where a choice takes effect, whether it came from
the mouse or the keyboard: it plays a cell, starts or restarts a round, changes an option,
changes screen or quits. `AppMatchOver` says whether a player has won the whole match.

Animations are not objects. A start time is stored, and `AppProgress` turns it into a number
from 0 to 1 when a frame is drawn. `AppTick` advances the hover highlights and reports whether
anything is still moving.

## 2. `src/sound/`: the sounds

### `Sound.h`, `Sound.c`

Uses `App` for the names of the sounds.

`SoundPlay` plays one of the files of `assets/sounds`, which CMake compiles in like the font. An
open sound device keeps the computer awake, so it is opened for the first sound, and the loop calls
`SoundClose` after 30 seconds without an event. Opening it is slow, so a short-lived thread does it.

## 3. `src/draw/`: the window and the paint

Everything that touches the screen goes through this folder. It knows nothing about the game.

### `Window.h`, `Window.c`: the window

Depends on nothing in the project.

`WindowOpen` starts SDL and creates the window and its renderer; `WindowClose` undoes it.
The window opens larger on a display whose scale is above 100%. `WindowSize` gives the size to draw
at, in pixels. Some systems report the mouse in larger units than pixels, so `WindowToPixels`
converts it. `WindowPresent` shows the finished frame, and `WindowRenderer` hands the renderer to
the two files below.

### `Draw.h`, `Draw.c`: shapes

Uses `Window`.

`DrawCapsule` (a line with round ends), `DrawPlate` (a rectangle with two corners cut off),
`DrawArc` (a ring or part of one) and `DrawRect`. The first three have smooth edges and can
glow: each is a few triangles sent to `SDL_RenderGeometry`, with an outer strip that fades to
transparent. `DrawMix` blends two colours; the screens use it to fade a colour into the
background.

### `Text.h`, `Text.c`: text

Uses `Window`, and the font that CMake compiles in.

`TextDraw` and `TextWidth`. SDL_ttf draws a string once, in white, into a texture; the texture
is kept and tinted each time it is used. `TextInit` loads the font and `TextQuit` frees it.

The font is `assets/Oxanium.ttf`. CMake turns it into `Font.c` in the build directory, one array
of bytes named `FONT_DATA`, so the game needs no file next to the executable.

## 4. `src/ui/`: positions and input

### `Layout.h`, `Layout.c`: where everything is

Uses `App` for the names of the widgets, and to know which menu buttons are showing.

`LayoutCompute` turns the size of the window into one `Layout`: the rectangle of every widget,
card and label, in window pixels. There are two arrangements, tall (scores above the board) and
wide (scores beside it); the one that gives the larger board is used. `LayoutHit` answers which
widget is at a point.

Drawing and input read the same `Layout`, so what is clicked is always what is shown.

### `Input.h`, `Input.c`: mouse and keyboard

Uses `App` and `Layout`.

`InputHandle` takes one SDL event. Mouse motion moves `focus`; a click that is pressed and
released on the same widget calls `AppActivate`; the arrow keys move `focus` over the board or
the menu, and Enter, Space, R and Esc call `AppActivate`. It returns true when the screen has to
be drawn again.

## 5. `src/screens/`: what the screens look like

These files read the state from `App` and the positions from `Layout`, and draw with `draw/`.
They change nothing.

### `Style.h`: the look

Uses `Game` for the two players.

The colours, the proportions of the marks, and two one-line helpers, `Ease` and `Inflate`.
Changing the look of the game starts here.

### `Paint.h`, `Paint.c`: the parts both screens share

Uses `Style`, `Draw`, `Text`, `App` and `Layout`.

`PaintPanel` (a bordered plate), `PaintMark` (an X or an O, as a neon tube), `PaintKeycap`
and `PaintButton`. `PaintLift` and `PaintOutline` say how a widget shows that it is hovered,
pressed or chosen with the keyboard.

### `MenuScreen.h`, `MenuScreen.c`: the menu

Uses `Paint` and everything `Paint` uses.

`MenuScreenDraw` draws the logo, the title, the start button (or Continue and New match), the option
rows and Quit.

### `GameScreen.h`, `GameScreen.c`: the game

Uses `Paint` and everything `Paint` uses.

`GameScreenDraw` draws the score cards, the status line, the board with its marks and win
lines, and the two buttons under it.

### `Render.h`, `Render.c`: one frame

Uses `MenuScreen`, `GameScreen`, `Style`, `Draw` and `Window`.

`Render` draws the background grid, then the screen that `App` says is showing, then the
scanlines, and presents the frame.

## 6. `src/Main.c`: start-up and the loop

Uses every folder.

`main` opens the window, runs the loop and shows a message box if start-up failed. One turn of
the loop:

1. `AppTick` advances the animations.
2. If something changed or an animation is running, `LayoutCompute` and `Render` draw a frame.
3. The loop waits for the next event: for as long as it takes when nothing moves, or for one
   frame while an animation runs.
4. Each waiting event goes to `InputHandle`, then the sound that it asked for is played.

So while nothing moves, nothing is drawn and the program sleeps.

Windows and macOS hold up step 3 for as long as the user drags the edge of the window.
`DrawResizing`, which SDL calls directly, draws the frames in the meantime.

## Build files

- `CMakeLists.txt` downloads SDL3 and SDL_ttf, generates the font, icon and sounds as C files, and builds every `.c` file under
  `src/` into one statically linked executable. A new source file is picked up without editing it.
  It also turns off the parts of SDL the game does not use, such as `SDL_CAMERA`: to use one, take
  it off that list.
- `packaging/` holds `package.cmake`, which says where each system expects the files and which kind of
  package it gets, and the descriptions that go with them: `windows.rc.in` (icon and version of the
  `.exe`), `Info.plist.in` (the macOS app) and `linux.desktop.in` (the entry in the Linux menus).
- `assets/icon.png`, `icon.ico` and `icon.icns` are the same icon for Linux, Windows and macOS.
- `CMakePresets.json` holds the ready-made configurations: `default`, `mingw`, and `sanitize`, a
  Debug build that stops at the first memory error, or undefined behaviour in the game's own code.
  The workflow presets `default` and `mingw` configure, build and package in one command.

## Continuous integration

`.github/workflows/ci.yml` runs on every push and pull request, in two stages:

1. **Check.** `analyze.sh` runs clang-tidy, with the settings in `.clang-tidy`, and GCC's analyzer.
   `play.sh` plays the real game, built with sanitizers, with a simulated mouse and keyboard:
   options, a win, a draw, a resize and quitting. It also fails if the game uses the processor while
   nothing moves. It clicks at fixed positions, so a change in `Layout.c` or in the menu may need a
   change there.
2. **Compile.** If both checks pass, the game is compiled for every system in the README, with
   warnings as errors. `debian-build.sh` does the 32-bit Linux builds in a Debian 12 container.

`.github/workflows/package.yml` makes the packages. It runs for a version tag, for a change to the
packaging, or by hand:

- `debian-package.sh` builds each Linux package in a Debian 12 container, so that it also runs on
  older systems, then plays it. `appimage.sh` turns the 64-bit ones into AppImages.
- On Windows and macOS, `open.ps1` and `start.sh` check that the packaged game opens.
- `check-package.sh` checks that each package holds the game and the licences, and that the game
  needs no library that is not part of the system.
- For a tag, the checks of `ci.yml` run first, and at the end a release is published with every
  package, their checksums, and a signed record that GitHub built them.
