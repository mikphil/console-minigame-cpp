<div align="center">

# ROBOTS HAVE RIGHTS TOO!

*A Windows console mini-game collection built from scratch in C++*

[![Language](https://img.shields.io/badge/C%2B%2B-17-blue?style=flat-square&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Platform](https://img.shields.io/badge/Platform-Windows%2010%2F11-0078D6?style=flat-square&logo=windows&logoColor=white)](https://www.microsoft.com/windows)
[![IDE](https://img.shields.io/badge/Visual%20Studio-2022-5C2D91?style=flat-square&logo=visualstudio&logoColor=white)](https://visualstudio.microsoft.com/)
[![License](https://img.shields.io/badge/License-MIT-22c55e?style=flat-square)](LICENSE)
[![Status](https://img.shields.io/badge/Status-Portfolio%20Complete-brightgreen?style=flat-square)]()

<br/>

> Play as a crab defending against falling water drops, then prove your reflexes and memory across five mini-games.  
> All rendering, input, and physics built from scratch using Win32 and the C++ Standard Library.

<br/>

**[Getting Started](#-getting-started) · [Architecture](#-architecture) · [Gameplay](#-gameplay) · [Technical Highlights](#-technical-highlights) · [Docs](docs/)**

</div>

---

## 📸 Demo

<div align="center">

![Gameplay demo](docs/screenshots/demo.gif)

**[⬇ Download the game](https://github.com/mikphil/console-minigame-cpp/releases/latest)** — a single `.exe`, nothing to install

</div>

| Title screen | Crab Rain — title | Crab Rain |
|:---:|:---:|:---:|
| ![Title screen](docs/screenshots/title.png) | ![Crab Rain title screen](docs/screenshots/crab-title.png) | ![Crab Rain](docs/screenshots/crab.png) |

| Let's Dance | Go or Stop — title | Robot Eyes |
|:---:|:---:|:---:|
| ![Let's Dance](docs/screenshots/arrows.png) | ![Go or Stop title screen](docs/screenshots/stopsign.png) | ![Robot Eyes](docs/screenshots/gaze.png) |

| Shape Memory | Robot Rights (typing) | Rankings |
|:---:|:---:|:---:|
| ![Shape Memory](docs/screenshots/memory.png) | ![Typing game](docs/screenshots/typing.png) | ![Rankings](docs/screenshots/rankings.png) |

---

## 📋 Overview

**ROBOTS HAVE RIGHTS TOO!** is a complete game built for a programming course project:

- One main loop and a `Scene` interface shared by all ten screens
- An off-screen canvas sent to the console in a single call per frame, so nothing flickers
- Event-based keyboard input with held / pressed / typed states
- A crab with gravity, jumping and shooting, simulated in fixed time steps
- Five mini-games built on a common `MiniGame` base class
- A persistent rankings file

---

## 🛠 Tech Stack

| Technology | Usage |
|---|---|
| **C++17** | Core language and standard library |
| **Win32 Console API** | `WriteConsoleOutputW` for output, `ReadConsoleInputW` for input |
| **MSVC v143 / MSBuild** | Compiler and build system (Visual Studio 2022) |

No game engines, graphics libraries, or package managers.

---

## ✨ Features

- **Flicker-free rendering** — each frame is composed off-screen and written at once
- **Correct Japanese text on any system locale** — Unicode output with full-width character handling
- **Non-blocking scenes** — every screen is animated and responsive, and `Esc` always works
- **Five mini-games** — Arrows, Stop Sign, Robot Gaze, Shape Memory, Typing
- **Animated title screens** — every game introduces itself with ASCII robots and a short tutorial
- **Fullscreen** — the console font is scaled so that the picture fills the screen
- **Grades and rankings** — S / A / B / C / D for the whole run, scores saved to `rankings.txt` next to the game

---

## 🚀 Getting Started

To just play, download `RobotsHaveRights.exe` from [Releases](https://github.com/mikphil/console-minigame-cpp/releases/latest) and run it. The file is not code-signed, so Windows may show a SmartScreen warning. To build it yourself:

### Prerequisites

| Requirement | Version |
|---|---|
| Windows | 10 or 11 (x64) |
| Visual Studio | 2022 (Community or higher) |
| Workload | **Desktop development with C++** |
| Toolset | MSVC v143 (included with the workload) |

### Build

```bat
git clone https://github.com/mikphil/console-minigame-cpp.git
cd console-minigame-cpp
```

**Option A — Visual Studio GUI**
1. Open `RobotsHaveRights.sln` in Visual Studio 2022
2. Set configuration to **Release x64**
3. Press `Ctrl+Shift+B` to build

**Option B — Developer Command Prompt**
```bat
msbuild RobotsHaveRights.vcxproj /p:Configuration=Release /p:Platform=x64
```

### Run

```bat
x64\Release\RobotsHaveRights.exe
```

Or press `Ctrl+F5` in Visual Studio to run without the debugger (recommended — keeps the console window open).

> The game starts **fullscreen**: the 80×25 picture is scaled up with the console font and centred. Press `F11` or `Alt+Enter` to switch to a window, or start it with `--windowed`. From Windows Terminal it opens its own classic console window, because Terminal does not let a program change the font.
>
> `--scene <name>` starts directly in one scene, e.g. `--scene gaze`.

---

## 🎮 Gameplay

```
Title ─► Crab (20 s) ─► Arrows (20 s) ─► Stop Sign (10 s) ─► Gaze (30 s)
  ▲                                                              │
  │                                                              ▼
Rankings ◄─ Name entry ◄─ Result and grade ◄─ Typing ◄─ Shape Memory (10 s)
```

| Screen | Key | Action |
|---|---|---|
| Everywhere | `Esc` | Back to the title; on the title, quit |
| Menus | `↑` `↓` `Enter` | Navigate, confirm |
| Main game | `A` `D` | Move |
| Main game | `↑` / `↓` | Jump / shoot |
| Main game | `Enter` | End the round early |
| Arrows, Gaze | Arrow keys | Match the direction |
| Stop Sign | `Space` | Hold during GO, release during STOP |
| Shape Memory | `←` `→` `Enter` | Choose a shape, confirm |
| Typing | Keyboard | Type the displayed text |

Rules, scoring and grades: [`docs/GAMEPLAY.md`](docs/GAMEPLAY.md).

---

## 🏗 Architecture

`App` runs the only loop in the program. Each frame it polls the input, updates the
current `Scene`, lets it draw into a `Canvas`, and presents the canvas on the console:

```cpp
class Scene {
    virtual void update(float dt) = 0;
    virtual void draw(Canvas& canvas) const = 0;
};
```

Scenes are created anew on every visit, so no state is left over from the previous
playthrough. Mini-games derive from `MiniGame`, which provides the title screen, timer,
score and summary screen.

Details: [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md).

---

## 📁 Project Structure

```
├── RobotsHaveRights.sln / .vcxproj
├── docs/                       architecture, gameplay guide, screenshots
└── src/
    ├── main.cpp                entry point, command-line options
    ├── app                     main loop, scene switching, fades
    ├── console, canvas, input  output, drawing, keyboard
    ├── scene.h, scenes.h       scene interface and factories
    ├── minigame                common flow of the mini-games
    ├── art                     robots and block lettering
    ├── title / crab / result / name_entry / rankings _scene.cpp
    ├── arrows / stopsign / gaze / memory / typing _scene.cpp
    └── rankings_store          rankings.txt reading and writing
```

---

## 💡 Technical Highlights

1. **One loop instead of nine.** The mini-games used to block in their own `Sleep` loops with separate buffers and input code. They are now ordinary scenes that only describe their rules.
2. **State that cannot leak.** The round timer used to be a global that was never reset, so a second playthrough ended immediately. Scene objects now live exactly as long as the screen is shown.
3. **Unicode in the Windows console.** Full-width characters occupy two linked cells; the canvas keeps the pairs intact under overlap, shake and clipping.
4. **Real key states.** "Hold Space" cannot be implemented reliably with `_kbhit`, which sees only auto-repeat. Key-down and key-up events solve this and also ignore input meant for other windows.

---

## 🔄 Refactoring History

1. **Original (January–March 2025)** — working course prototype.
2. **First clean-up** — shared constants and console buffer.
3. **Rewrite on a common core** — scenes, canvas and event-based input; the closed course library is no longer needed to build.

---

## 📄 License

Distributed under the MIT License. See [`LICENSE`](LICENSE) for details.

---

<div align="center">

Built with C++ · Win32 API · Visual Studio 2022

*Course project — AT11A241, January 2025*

</div>
