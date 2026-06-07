<div align="center">

# ROBOTS HAVE RIGHTS TOO!

*A Windows console mini-game collection built from scratch in C++*

[![Language](https://img.shields.io/badge/C%2B%2B-11-blue?style=flat-square&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Platform](https://img.shields.io/badge/Platform-Windows%2010%2F11-0078D6?style=flat-square&logo=windows&logoColor=white)](https://www.microsoft.com/windows)
[![IDE](https://img.shields.io/badge/Visual%20Studio-2022-5C2D91?style=flat-square&logo=visualstudio&logoColor=white)](https://visualstudio.microsoft.com/)
[![License](https://img.shields.io/badge/License-MIT-22c55e?style=flat-square)](LICENSE)
[![Status](https://img.shields.io/badge/Status-Portfolio%20Complete-brightgreen?style=flat-square)]()

<br/>

> Play as a crab defending against falling water drops, then prove your reflexes and memory across five mini-games.  
> All rendering, physics, and collision detection built from scratch using Win32 and the C++ Standard Library.

<br/>

**[Getting Started](#-getting-started) · [Architecture](#-architecture) · [Gameplay](#-gameplay) · [Technical Highlights](#-technical-highlights) · [Docs](docs/)**

</div>

---

## 📸 Demo

> **To add your own screenshots/GIF:** Run the game, capture with Xbox Game Bar (`Win+G`) or ShareX, and replace the placeholders below.  
> See [`docs/screenshots/`](docs/screenshots/) for naming conventions and sizing guide.

| Title Screen | Main Game | Mini-Game: Shape Memory |
|:---:|:---:|:---:|
| ![title](docs/screenshots/title.png) | ![game](docs/screenshots/game.png) | ![kioku](docs/screenshots/kioku.png) |

| Mini-Game: Typing | Rankings |
|:---:|:---:|
| ![typing](docs/screenshots/typing.png) | ![rankings](docs/screenshots/rankings.png) |

> **Tip for portfolio:** Record a 15–30 second GIF of a full run and embed it at the top of this section. Tools: [ScreenToGif](https://www.screentogif.com/) (free, Windows).

---

## 📋 Overview

**ROBOTS HAVE RIGHTS TOO!** is a complete game built for a programming course project. The goal was to go beyond basic console output and implement real game-engine concepts:

- A **scene state machine** that manages 9+ distinct screens with clean `Init/Update/Draw/Finalize` lifecycle hooks
- A **double-buffered renderer** using the Win32 `WriteConsoleOutputA` API to eliminate screen flicker entirely
- A **physics system** with gravity, velocity, friction, AABB collision detection, and a character state machine (Idle → Walk → Jump → Fall)
- **Five distinct mini-games**, each with its own timing system, scoring logic, and rendering approach
- **Persistent score storage** in a tab-delimited file with sorted rankings display

The project was subsequently refactored through a structured 7-phase improvement plan — fixing critical bugs, eliminating code duplication (~300 lines removed), and adding architectural improvements — with the goal of producing portfolio-quality code.

---

## 🛠 Tech Stack

| Technology | Usage |
|---|---|
| **C++11** | Core language; `constexpr`, `auto`, range-based for, `std::chrono` |
| **Win32 API** | Console handle management, `WriteConsoleOutputA`, `CHAR_INFO`, cursor control |
| **MSVC v143** | Compiler toolset (Visual Studio 2022) |
| **MSBuild** | Build system via `.vcxproj` project file |
| **C++ Standard Library** | `std::vector`, `std::string`, `std::chrono::steady_clock`, file I/O streams |
| **conioex** | Course-provided input library: per-frame key trigger / press / release states |

No external game engines, graphics libraries, or package managers. Every rendering and physics system is hand-written.

---

## ✨ Features

- **Flicker-free rendering** — Shared `ConsoleBuffer` namespace wraps a `CHAR_INFO[80×25]` staging buffer; one `WriteConsoleOutputA` call per frame writes atomically to the console, eliminating partial-frame flicker
- **Real physics** — Floating-point position with gravity, velocity, friction (`PLAYER_BRAKE = 0.5f` per frame), AABB collision probing, and snap-to-threshold velocity clamping
- **Data-driven scene dispatch** — Mini-game sequence managed by a function pointer array + single index counter; adding a new game is two array entries, not a new if/else branch
- **Five mini-games** — Arrow Simon Says, Stop Sign Reaction, Robot Gaze Match, Shape Memory, Typing Challenge; each with independent timer, scoring, and animated UI
- **Persistent rankings** — Scores saved to `rankings.txt` (tab-delimited) with animated scan-line and fade-in display effects
- **Grade system** — S / A / B / C / D grades calculated on the result screen (S ≥ 2000, A ≥ 1500, B ≥ 1000, C ≥ 500)
- **Input validation** — 20-character cap on class code and nickname fields; tab-delimited format handles names with spaces correctly

---

## 🚀 Getting Started

### Prerequisites

| Requirement | Version |
|---|---|
| Windows | 10 or 11 (x64) |
| Visual Studio | 2022 (Community or higher) |
| Workload | **Desktop development with C++** |
| Toolset | MSVC v143 (included with the workload) |

> ⚠️ **Path note:** If you clone this into a directory with Japanese or other multi-byte characters in the path, MSBuild may fail to locate the pre-compiled `Library/` files. Clone to a simple path like `C:\Projects\robots-have-rights\`.

### Build

```bat
git clone https://github.com/<your-username>/robots-have-rights-too.git
cd robots-have-rights-too
```

**Option A — Visual Studio GUI**
1. Open `20241217_CP11_02.sln` in Visual Studio 2022
2. Set configuration to **Debug x64** or **Release x64**
3. Press `Ctrl+Shift+B` to build

**Option B — Developer Command Prompt**
```bat
msbuild 20241217_CP11_02.vcxproj /p:Configuration=Debug /p:Platform=x64
```

### Run

```bat
x64\Debug\20241217_CP11_02.exe
```

Or press `Ctrl+F5` in Visual Studio to run without the debugger (recommended — keeps the console window open).

> The game expects an **80×25 console window**. Visual Studio sets this automatically. If the window is a different size, rendering will be offset.

---

## 🎮 Gameplay

### Game Flow

```
┌─────────────┐
│ Title Screen │  ← Up/Down to navigate, Enter to select
└──────┬──────┘
       │ Start
       ▼
┌─────────────┐
│  Main Game  │  ← A/D to move, ↑ to jump, ↓ to shoot (20 seconds)
└──────┬──────┘
       │ Time expires or Enter
       ▼
┌─────────────────────┐
│  Mini-Game Sequence │  ← 5 games, plays automatically in order
│  1. Arrow Simon Says │  ← Arrow keys (20 seconds)
│  2. Stop Sign React  │  ← Space bar hold/release (10 seconds)
│  3. Robot Gaze Match │  ← Arrow keys (30 seconds)
│  4. Shape Memory     │  ← Left/Right + Enter (10 seconds)
│  5. Typing Challenge │  ← Keyboard
└──────┬──────────────┘
       │
       ▼
┌──────────────┐     ┌───────────┐
│ Enter Name   │────►│ Rankings  │────► Title Screen
└──────────────┘     └───────────┘
```

### Controls

| Screen | Key | Action |
|---|---|---|
| Title / Menus | `↑` `↓` | Navigate |
| Title / Menus | `Enter` | Confirm |
| Main Game | `A` `D` | Move left / right |
| Main Game | `↑` | Jump |
| Main Game | `↓` | Shoot |
| Main Game | `Enter` | End round early |
| Arrow game | `↑` `↓` `←` `→` | Match displayed direction |
| Stop Sign | `Space` | Hold during GO, release during STOP |
| Gaze game | `↑` `↓` `←` `→` | Match robot's gaze direction |
| Shape Memory | `←` `→` | Cycle shapes (■ ▲ X ●) |
| Shape Memory | `Enter` | Confirm selection |
| Typing | Keyboard | Type displayed text |
| Name entry | `Backspace` | Delete last character |
| Name entry | `Enter` | Confirm |

### Scoring

| Event | Points |
|---|---|
| Enemy collision (main game) | +10 |
| Correct arrow / gaze | +10 |
| Wrong arrow / gaze | −10 |
| Correct shape | +10 |
| Shape time bonus | `remaining_seconds × 10` |

| Grade | Threshold |
|---|---|
| S | ≥ 2,000 |
| A | ≥ 1,500 |
| B | ≥ 1,000 |
| C | ≥ 500 |
| D | < 500 |

---

## 🏗 Architecture

### Scene State Machine

The entire application is driven by a `GAMESCENE` enum. `main.cpp` runs a central loop that calls `Init`, `Update`, and `Draw` for the current scene. Transitions happen by calling `SetScene(GAMESCENE)` from within any system.

```
SCENE_TITLE ──► SCENE_GAME ──► SCENE_ARROWS ─┐
     ▲                                         │ OtherGames() function
     │    ┌── SCENE_STOPSIGN ◄─────────────────┤ pointer array dispatch
     │    │── SCENE_GAZE                        │
     │    │── SCENE_KIOKU                       │
     │    │── SCENE_TYPING ◄───────────────────┘
     │    │
     │    ▼
     │ SCENE_INPUT ──► SCENE_RANKINGS ──────────┘
     │
     └── SCENE_RESULT (Enter from SCENE_GAME)
```

Mini-game sequencing uses a **function pointer dispatch table** — not if/else chains:

```cpp
using MiniGameFn = void(*)();
static const MiniGameFn miniGames[] = { arrows, stopsign, robotGazeGame, kioku, typing };
static int miniGameIndex = 0;
// miniGames[miniGameIndex++]() — adding a game is two array entries
```

### ConsoleBuffer Rendering Pipeline

Each frame follows a strict **prepare → write → flush** cycle:

```
ConsoleBuffer::Clear()          // fill CHAR_INFO[2000] with spaces
      │
      ▼
WriteString / WriteCentered     // write characters + color into staging buffer
DrawBorder / DrawAsciiArt       // composited layer by layer
      │
      ▼
ConsoleBuffer::Render()         // WriteConsoleOutputA — ONE syscall, atomic
```

`CHAR_INFO` stores both the character byte and its 16-bit color attribute in a single struct. Writing the entire 80×25 region atomically means the screen is never in a partial-draw state — eliminating flicker without requiring double-buffered window handles.

### Physics System

The player runs a **four-state machine** with distinct input handling and collision probing per state:

```
IDLE ──[A/D pressed]──► WALK ──[no floor below]──► FALL
  ▲                       │                          │
  └──[velocity ≈ 0]───────┘     [↑ pressed]          │
                                     │               │
                          JUMP ◄─────┘               │
                            └────[vy > 0]────────────┘
                                                      │
                                     WALK ◄───[floor hit]
```

Collision is probed *before* movement at offset points (foot check `py+1`, ceiling check `py-1`, leading edge `px±width`), so the player never clips through geometry.

---

## 📁 Project Structure

```
robots-have-rights-too/
│
├── README.md                        ← You are here
├── LICENSE
├── .gitignore
│
├── docs/
│   ├── ARCHITECTURE.md              ← Deep-dive technical documentation
│   ├── GAMEPLAY.md                  ← Extended gameplay and scoring guide
│   └── screenshots/                 ← Add your screenshots/GIFs here
│
├── 20241217_CP11_02.sln             ← Visual Studio solution
├── 20241217_CP11_02.vcxproj         ← MSBuild project file
├── 20241217_CP11_02.vcxproj.filters ← Solution Explorer folder groupings
│
├── Library/                         ← Pre-compiled conioex input library
│   ├── HEW_x64_Debug.lib
│   └── HEW_x64_Release.lib
│
├── ── Core ──────────────────────────────────────────────────
├── main.cpp / common.h              ← Game loop, scene enum, shared types
├── title.cpp / .h                   ← Title screen with animated robot menu
├── game.cpp / .h                    ← Main platformer (physics, enemies)
├── result.cpp / .h                  ← Score display and grade calculation
├── transitions.cpp / .h             ← Scene fade effects
│
├── ── Systems ───────────────────────────────────────────────
├── Player.cpp / .h                  ← Walk/jump/fall/idle state machine
├── enemy.cpp / .h                   ← Enemy spawn, fall, splash animation
├── bullet.cpp / .h                  ← Projectile creation and update
├── field.cpp / .h                   ← Ground collision geometry
├── collision.cpp / .h               ← AABB collision detection functions
├── key.cpp / .h                     ← Per-frame key trigger/press/release
│
├── ── Mini-games ────────────────────────────────────────────
├── arrows.cpp / .h                  ← Arrow Simon Says (20s)
├── stopsing.cpp / stopsign.h        ← Stop Sign reaction game (10s)
├── gaze.cpp / .h                    ← Robot Gaze direction match (30s)
├── kioku.cpp / .h                   ← Shape Memory game (10s)
├── typing.cpp / .h                  ← Typing accuracy challenge
│
├── ── UI ────────────────────────────────────────────────────
├── Input.cpp / .h                   ← Class code + nickname entry
├── rankings.cpp / .h                ← Load, sort, and display rankings
│
├── ── Shared ────────────────────────────────────────────────
├── console_buffer.cpp / .h          ← Shared Win32 CHAR_INFO renderer
├── constants.h                      ← Screen size, colors, key codes
├── conioex.h                        ← Input abstraction header
│
└── rankings.txt                     ← Player scores (tab-delimited, git-ignored)
```

---

## 💡 Technical Highlights

Five engineering challenges worth discussing in an interview:

### 1. Double-Buffered Console Rendering
Eliminated screen flicker by maintaining a `CHAR_INFO[80×25]` staging buffer in memory. All draw calls write into the buffer; a single `WriteConsoleOutputA` flushes it atomically to the screen. Extracted from four copy-pasted implementations into one shared `ConsoleBuffer` namespace, removing ~300 lines of duplicated code.

### 2. Game Loop Timing Bug
Found and fixed a subtle per-frame score accumulation bug. `g_score += gamescore` ran inside `UpdateGame()` (called ~60×/second), multiplying a single hit's score by the remaining frame count — producing inflated scores like `101,344`. Fixed by moving the commit to `FinalizeGame()`, which runs exactly once on scene exit.

### 3. Physics State Machine
Implemented gravity, velocity, friction, and jump/fall from scratch in floating-point console coordinates. A four-state machine (Idle/Walk/Jump/Fall) probes collision one step ahead of movement, preventing geometry clipping. Friction uses per-frame multiplication with a `VELOCITY_STOP_THRESHOLD` snap to prevent infinite sub-pixel drift.

### 4. Data-Driven Scene Dispatch
Replaced seven brittle static boolean flags (one per mini-game) with a function pointer array and a single index counter. Adding a new mini-game now requires two array entries instead of a new if/else branch and cleanup block. Also fixed the bug this design caused: `executedInput = true` (should have been `executedRankings = true`) silently skipped the rankings screen on every replay.

### 5. Serialization Format Design
The original space-delimited rankings format (`RSR YFY 840`) silently breaks for nicknames with spaces. Switched to tab-delimited throughout — coordinating the write path (`Input.cpp`), the read path (`rankings.cpp`), and the existing data file — and added a 20-character input cap at the entry point.

> See [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) for detailed explanations with code evidence.

---

## 🔄 Refactoring History

This project was built in two phases:

**Phase 1 — Original Implementation**
Working prototype with all features functional: state machine, physics, five mini-games, file I/O.

**Phase 2 — 7-Phase Improvement Plan**
Systematic code review identified and resolved:
- 3 crash/logic bugs (wrong variable, scene flag, file format)
- ~300 lines of duplicated buffer boilerplate (extracted to `ConsoleBuffer`)
- ~50 duplicate constant definitions (centralized in `constants.h`)
- 7 static bool flags replaced with data-driven dispatch
- Incomplete result screen (added grade calculation and score display)
- Function name typo, per-frame score bug, `clock()` → `std::chrono` timing

This second pass demonstrates the ability to read, critique, and systematically improve existing code — a core skill in professional software development.

---

## 📄 License

Distributed under the MIT License. See [`LICENSE`](LICENSE) for details.

---

<div align="center">

Built with C++ · Win32 API · Visual Studio 2022

*Course project — AT11A241, January 2025*

</div>
