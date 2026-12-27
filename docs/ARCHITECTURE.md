# Architecture — ROBOTS HAVE RIGHTS TOO!

## Overview

```
main.cpp ──► App ──┬── Console   the real console window (setup, output, cleanup)
                   ├── Canvas    80x25 off-screen grid of cells
                   ├── GameContext { Input, random generator, total score }
                   └── Scene     the current screen
                         ├── TitleScene, CrabScene, ResultScene,
                         │   NameEntryScene, RankingsScene
                         └── MiniGame (intro → play → summary)
                               └── ArrowsScene, StopSignScene, GazeScene,
                                   MemoryScene, TypingScene
```

There is exactly one loop in the program (`App::run`). Each frame it polls the
keyboard, calls `scene->update(dt)`, lets the scene draw into the canvas, and
sends the canvas to the console. Scenes never sleep, never read the keyboard
directly and never write to the console.

## Scenes (`scene.h`, `scenes.h`, `app.cpp`)

A scene implements two functions:

| Function | Responsibility |
|---|---|
| `update(dt)` | Read `ctx.input`, advance the state by `dt` seconds, call `finish()` when done |
| `draw(canvas)` | Paint the current state; `const`, so it cannot change it |

Every visit creates a new scene object, so state cannot leak from one playthrough
into the next. `finish()` moves to the next scene in the order of `SceneId`;
`finish(id)` names a destination explicitly. `App` plays the fade between scenes
and handles `Esc`.

The concrete classes are private to their `.cpp` files. `scenes.h` exposes only
one factory function per scene.

**Adding a mini-game:** derive from `MiniGame`, add a factory to `scenes.h`, a
value to `SceneId` at the position where it should be played, and a line to
`createScene()`.

## Mini-games (`minigame.h`)

`MiniGame` owns the flow common to all five games: the countdown (or waiting for
Enter), the round timer, screen shake, the score, and the summary screen. A
derived class supplies `play(dt)`, `drawPlay(canvas)` and the texts.

## Rendering (`canvas.h`, `console.h`)

`Canvas` is an array of `CHAR_INFO` cells. `Console::present` sends it with a
single `WriteConsoleOutputW` call, so a half-drawn frame is never visible.
Unchanged frames are skipped.

Text is UTF-16, so it displays correctly whatever the system locale is. Two rules
matter for Japanese text:

- A full-width character takes two cells, marked `COMMON_LVB_LEADING_BYTE` and
  `COMMON_LVB_TRAILING_BYTE`. `Canvas::put` keeps such pairs consistent when one
  half is overwritten.
- Symbols such as `■ ● → …` have *ambiguous* width: the classic console may draw them
  two cells wide and Windows Terminal one. The game does not use them.

Inversion, shake and fade are post-processing steps on the canvas.

## Input (`input.h`)

Built from console key events (`ReadConsoleInputW`):

| Function | Meaning |
|---|---|
| `held(key)` | The key is down right now |
| `pressed(key)` / `presses()` | Keys that went down this frame, without auto-repeat |
| `typed()` | Characters, including auto-repeat (name entry, typing game) |

Unlike `GetAsyncKeyState`, this ignores keys typed into other windows. Unlike
`_kbhit`/`_getch`, it knows whether a key is still held, which the Stop Sign game
depends on.

## Main game physics (`crab_scene.cpp`)

The simulation advances in fixed steps of 1/60 s regardless of the frame rate.
Speeds are given in cells per second. Collisions are simple box checks, and the
crab is clamped to the screen edges and the ground.

## Rankings (`rankings_store.h`)

`rankings.txt` lives in the working directory: UTF-8, one record per line,
`class<TAB>name<TAB>score`. Control characters, including tabs, cannot be typed
into a name. Records saved by older versions in Shift-JIS are still readable.
Malformed lines are skipped.

## Development aid

`--windowed` starts in a normal 80x25 window instead of fullscreen.

`20241217_CP11_02.exe --scene gaze` starts directly in a scene. Names: `title`,
`crab`, `arrows`, `stopsign`, `gaze`, `memory`, `typing`, `result`, `name`,
`rankings`.
