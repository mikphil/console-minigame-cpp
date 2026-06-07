# Architecture — ROBOTS HAVE RIGHTS TOO!

This document explains the core technical systems in depth. It is intended for technical reviewers, future contributors, and interview preparation.

---

## Table of Contents

1. [Project Structure at a Glance](#1-project-structure-at-a-glance)
2. [Scene State Machine](#2-scene-state-machine)
3. [ConsoleBuffer Rendering Pipeline](#3-consolebuffer-rendering-pipeline)
4. [Physics and Character Controller](#4-physics-and-character-controller)
5. [AABB Collision Detection](#5-aabb-collision-detection)
6. [Mini-Game Sequencing](#6-mini-game-sequencing)
7. [Rankings Persistence](#7-rankings-persistence)
8. [Input System](#8-input-system)
9. [Shared Constants Module](#9-shared-constants-module)
10. [Known Limitations](#10-known-limitations)

---

## 1. Project Structure at a Glance

```
┌──────────────────────────────────────────────────────────┐
│                        main.cpp                          │
│    Game Loop: Init → [Update → Draw] × N → Finalize      │
│    Owns: GAMESCENE dispatch, Win32 init, HEW framework   │
└────────────────────────┬─────────────────────────────────┘
                         │ SetScene / GetScene
          ┌──────────────┼──────────────┐
          │              │              │
     ┌────▼────┐   ┌─────▼─────┐  ┌───▼──────┐
     │  Core   │   │  Systems  │  │   UI     │
     │ title   │   │  Player   │  │  Input   │
     │ game    │   │  enemy    │  │ rankings │
     │ result  │   │  bullet   │  └──────────┘
     │transitions  │  field    │
     └─────────┘   │ collision │  ┌──────────┐
                   │   key     │  │Mini-games│
                   └───────────┘  │ arrows   │
                                  │ stopsign │
                   ┌──────────┐   │  gaze    │
                   │  Shared  │   │  kioku   │
                   │constants │   │  typing  │
                   │ console_ │   └──────────┘
                   │  buffer  │
                   └──────────┘
```

---

## 2. Scene State Machine

### Enum Definition (`common.h`)

```cpp
enum GAMESCENE {
    SCENE_TITLE,
    SCENE_GAME,
    SCENE_STOPSIGN,
    SCENE_TYPING,
    SCENE_ARROWS,
    SCENE_KIOKU,
    SCENE_GAZE,
    SCENE_INPUT,
    SCENE_RANKINGS,
    SCENE_RESULT
};
```

### Dispatch Loop (`main.cpp`)

`main.cpp` contains arrays of function pointers indexed by `GAMESCENE`. Each scene provides three functions: `Init*()`, `Update*()`, `Draw*()`. The loop calls the active scene's functions every iteration:

```
while (running) {
    if (scene changed) { Finalize(old); Init(new); }
    Update(current);
    Draw(current);
    Sleep(frameDelay);
}
```

`SetScene(GAMESCENE)` sets a pending flag that is resolved at the top of each loop iteration, ensuring `Finalize` always runs before `Init` and no mid-frame transitions occur.

### Scene Lifecycle Contract

| Function | Responsibility |
|---|---|
| `Init*()` | Allocate/reset state, clear screen, flush keyboard |
| `Update*()` | Read input, advance simulation, call `SetScene` to transition |
| `Draw*()` | Write to buffer or console; no state changes |
| `Finalize*()` | Commit final values (e.g., score), release resources |

---

## 3. ConsoleBuffer Rendering Pipeline

### Problem: Console Flicker

Clearing the console with `system("cls")` or `SetConsoleCursorPosition` + character output creates visible flicker because the screen is blank between the clear and the redraw. At 60fps this is severe.

### Solution: Atomic Buffer Write

`WriteConsoleOutputA` writes the entire console region in a single kernel call. The screen is never in a partially-drawn state.

```cpp
// console_buffer.cpp
namespace ConsoleBuffer {
    std::vector<CHAR_INFO> buf(SCREEN_WIDTH * SCREEN_HEIGHT);

    void Render() {
        COORD size   = { SCREEN_WIDTH, SCREEN_HEIGHT };
        COORD origin = { 0, 0 };
        SMALL_RECT region = { 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1 };
        WriteConsoleOutputA(GetStdHandle(STD_OUTPUT_HANDLE),
                            buf.data(), size, origin, &region);
    }
}
```

### CHAR_INFO Layout

Each cell in the buffer holds:
```
struct CHAR_INFO {
    union { WCHAR UnicodeChar; CHAR AsciiChar; } Char;
    WORD Attributes;   // bits 0-3: foreground color, bits 4-7: background color
};
```
The 16-bit `Attributes` field encodes the Windows console color palette (values 0–15 for foreground, shifted left 4 for background).

### Frame Cycle

```
ConsoleBuffer::Clear(fillColor)
        │
        ├── WriteString(x, y, text, color)
        ├── WriteCentered(y, text, color)
        ├── DrawBorder(x, y, w, h, color)
        └── DrawAsciiArt(x, y, lines, color)
                │
                ▼ index arithmetic: buf[y * SCREEN_WIDTH + x]
                │
        ConsoleBuffer::Render()   ← ONE WriteConsoleOutputA call
```

### Why a Shared Namespace (not a class)

The buffer is a process-global singleton — there is exactly one console, one render target, one 80×25 region. A namespace with an `extern` buffer vector expresses this directly without the overhead of instance management or the confusion of a `static` class. All four mini-games and the rankings screen share the same buffer transparently.

---

## 4. Physics and Character Controller

### State Machine

```cpp
enum PLAYERMODE { PLAYER_IDLE, PLAYER_WALK, PLAYER_JUMP, PLAYER_FALL };
```

Each state is a separate function. The current state's function is called once per `UpdatePlayer()`:

#### IDLE
- Velocity zeroed.
- Transitions to WALK on A/D, to JUMP on ↑.

#### WALK
- Applies `PLAYER_SPEED_X` on A/D.
- On key release: `VelocityX *= PLAYER_BRAKE` (0.5) per frame.
- Snaps to zero when `fabs(VelocityX) < VELOCITY_STOP_THRESHOLD` (0.05f) → transitions to IDLE.
- Probes `(px, py+1.0f)` — if no floor, transitions to FALL.
- Probes leading edge `(px ± Width, py)` — if wall, zeroes velocity.

#### JUMP
- Applies gravity: `VelocityY += AccelerationY` (9.8/350 per frame).
- When `VelocityY > 0` (apex reached), transitions to FALL.
- Ceiling probe: `(px, py-1.0f)` — if hit, zeroes both velocities.

#### FALL
- Gravity continues accumulating.
- Fall speed clamped: `if (VelocityY > 1.0f) VelocityY = 1.0f;`
- Foot probe: `(px, py+1.0f)` — on hit, transitions to WALK.

### Ghost-Character Problem

The console doesn't erase automatically. The player stores `PositionXOld/YOld`:

```cpp
// DrawPlayer(): erase old position, draw new position
gotoxy((int)Player.PositionXOld, (int)Player.PositionYOld);
std::cout << " ";
gotoxy((int)Player.PositionX, (int)Player.PositionY);
std::cout << "M";
Player.PositionXOld = Player.PositionX;
Player.PositionYOld = Player.PositionY;
```

Without this, every position the player ever occupied would remain on screen.

### Key Constants (`Player.h`)

```cpp
#define PLAYER_SPEED_X      (0.9f)
#define PLAYER_SPEED_Y      (PLAYER_SPEED_X / 2.0f)
#define PLAYER_GRAVITY      (9.8f / 350.0f)
#define PLAYER_JUMP_SPEED   (PLAYER_SPEED_Y * 5.0f)
#define PLAYER_BRAKE        (0.5f)
constexpr float VELOCITY_STOP_THRESHOLD = 0.05f;
```

---

## 5. AABB Collision Detection

### Core Algorithm (`collision.cpp`)

Axis-Aligned Bounding Box collision tests whether two rectangles overlap by ruling out four non-overlap conditions:

```cpp
bool CollisionBoxBox(float L1x, float L1y, float S1x, float S1y,
                     float L2x, float L2y, float S2x, float S2y) {
    float R1x = L1x + S1x,  R1y = L1y + S1y;
    float R2x = L2x + S2x,  R2y = L2y + S2y;
    // Non-overlapping if any of these are true:
    if (R1x < L2x) return false;   // box1 entirely left of box2
    if (L1x > R2x) return false;   // box1 entirely right of box2
    if (L2y > R1y) return false;   // box2 entirely below box1
    if (R2y < L1y) return false;   // box2 entirely above box1
    return true;
}
```

### Usage Patterns

| Collision type | Function | Called from |
|---|---|---|
| Point vs. rectangle | `CollisionPointBox` | Field landing probes in Player states |
| Rectangle vs. rectangle | `CollisionBoxBox` | All other collisions |
| Player vs. field | `CollisionPlayerField` | All four player states |
| Bullet vs. enemy | `CollisionBulletEnemy` | `bullet.cpp` update loop |
| Player vs. enemy | `CollisionPlayerEnemy` | `UpdateGame()` |
| Enemy vs. field | `CollisionEnemyField` | `UpdateEnemy()` |

### Probe-Based vs. Reactive Collision

Collision is checked *before* the position update using offset probe points, not *after*. This prevents tunneling (passing through thin geometry at high velocity) and avoids the "vibrating at walls" artifact common with reactive collision.

---

## 6. Mini-Game Sequencing

### Before: 7 Static Boolean Flags

```cpp
// Fragile — adding game #6 requires a new bool, a new branch, a new cleanup block
static bool executedArrows   = false;
static bool executedStopsign = false;
// ... 5 more
if (!executedArrows) { CleanupBeforeScene(); arrows(); executedArrows = true; }
else if (!executedStopsign) { ... }
```

This design directly caused a bug: `executedInput = true` was written instead of `executedRankings = true`, silently skipping the rankings screen on every replay after the first.

### After: Function Pointer Array + Index Counter

```cpp
using MiniGameFn = void(*)();
static const MiniGameFn miniGames[] = { arrows, stopsign, robotGazeGame, kioku, typing };
constexpr int MINI_GAME_COUNT = 5;
static int miniGameIndex = 0;

// In OtherGames():
if (miniGameIndex < MINI_GAME_COUNT) {
    CleanupBeforeScene();
    miniGames[miniGameIndex]();
    miniGameIndex++;
} else if (miniGameIndex == MINI_GAME_COUNT) {
    CleanupBeforeScene();
    ShowPlayerInputScreen(g_score);
    miniGameIndex++;
} else {
    CleanupBeforeScene();
    ShowRankings();
    miniGameIndex = 0;   // reset for replay
    SetScene(SCENE_TITLE);
}
```

Adding a sixth mini-game: insert `newGame` into `miniGames[]` and increment `MINI_GAME_COUNT`. Nothing else changes.

---

## 7. Rankings Persistence

### File Format

Tab-delimited (`\t`), one record per line:

```
ClassCode<TAB>Nickname<TAB>Score
RSR       YFY       840
A01       Player1   1250
```

**Why tabs?** Space-delimited format silently breaks for nicknames with spaces ("John Doe" → misparses "Doe" as the score field). Tabs don't appear in names entered via standard keyboard input.

### Write Path (`Input.cpp`)

```cpp
outFile << record.classCode << "\t" << record.nickname << "\t" << record.score << "\n";
```

Input is capped at 20 characters via:
```cpp
else if (classCode.size() < MAX_INPUT_LENGTH) {
    classCode.push_back(ch);
}
```

### Read Path (`rankings.cpp`)

Mixed `getline` / `>>` parsing handles the three-field format:

```cpp
if (getline(iss, record.classCode, '\t') &&
    getline(iss, record.nickname,  '\t') &&
    (iss >> record.score)) {
    records.push_back(record);
}
```

`getline` with `\t` delimiter consumes up to the tab; `>>` for the integer consumes up to whitespace and handles the trailing newline.

---

## 8. Input System

The `conioex` library (pre-compiled, provided by the course framework) wraps `_kbhit` / `_getch` to provide per-frame key state:

| Function | Fires when |
|---|---|
| `IsKeyTrigger(key)` | Key first pressed (one frame only) |
| `IsKeyPress(key)` | Key held down (every frame) |
| `IsKeyRelease(key)` | Key first released (one frame only) |

Key states are updated once at the top of `UpdatePlayer()` / each scene's `Update`. This ensures consistent input behavior regardless of frame rate and eliminates the "held key triggers multiple times" problem that raw `_getch` loops produce.

For mini-games that use `_kbhit` / `_getch` directly (arrows, kioku, stopsign), the keyboard buffer is flushed via `while (_kbhit()) _getch();` in `CleanupBeforeScene()` to prevent queued inputs from the previous scene bleeding into the next.

---

## 9. Shared Constants Module

`constants.h` is `#pragma once` and included by every translation unit that needs shared values. It uses `constexpr` (compile-time constants, no storage allocated) rather than `#define` (which has no type safety and no scope):

```cpp
// constants.h
constexpr int  SCREEN_WIDTH  = 80;
constexpr int  SCREEN_HEIGHT = 25;
constexpr WORD COLOR_WHITE   = 15;
constexpr WORD COLOR_RED     = 12;
constexpr int  KEY_LEFT      = 75;
constexpr int  SCORE_CORRECT = 10;
constexpr int  MAX_INPUT_LENGTH = 20;
// ... 25 more
```

Before this file existed, `const WORD COLOR_RED = 12` was defined independently in five separate `.cpp` files. A change to any color value required finding and editing each one.

---

## 10. Known Limitations

| Issue | Location | Notes |
|---|---|---|
| `clock()` usage | `title.cpp`, `typing.cpp`, `arrows.cpp`, `gaze.cpp` | Should be `std::chrono::steady_clock` for correctness on modern CPUs. Replaced in `kioku.cpp`; remaining files are candidates for the same update. |
| No `deltaTime` scaling in main game | `game.cpp` | Physics uses `1.0f/60.0f` hardcoded. On machines that can't maintain 60fps, the game runs slow. |
| `system("cls")` in transitions | `CleanupBeforeScene()` | Causes a brief flash. Replaceable with a `ConsoleBuffer::Clear()` + `Render()` call. |
| `stopsing.cpp` (filename typo) | Build system | Source file is named `stopsing.cpp`, header is `stopsign.h`. Harmless but inconsistent. |
| No windowed size enforcement | `main.cpp` | If the user resizes the console window, rendering offsets. Could be enforced with `SetConsoleWindowInfo`. |
