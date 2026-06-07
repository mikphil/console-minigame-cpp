# Gameplay Guide — ROBOTS HAVE RIGHTS TOO!

---

## Full Game Flow

```
Title Screen
├── Start          → Main Game → Mini-games → Input → Rankings → Title
├── Rankings       → View high scores → Title
└── Exit           → Quit
```

---

## Title Screen

Navigate with `↑` / `↓`. Confirm with `Enter`.

The title screen features an animated ASCII robot and a scrolling background. The three menu options cycle highlight colors to indicate selection.

---

## Main Game — Crab vs. Water Drops

**Duration:** 20 seconds (auto-advances) or press `Enter` to end early and advance to the result screen.

**Objective:** Survive the falling water drops. Colliding with a drop scores +10 points.

**Player controls:**

| Key | Action |
|---|---|
| `A` | Move left |
| `D` | Move right |
| `↑` | Jump |
| `↓` | Shoot |
| `Enter` | End game and go to Result screen |

**Physics details:**
- Gravity pulls the player down constantly
- Jump has an ascent phase and a fall phase (velocity sign change at apex)
- Horizontal deceleration applies when no movement key is held
- Player is bounded by the field edges

**Enemies:**
- Water drops fall from the top of the screen
- On collision with the player, a splash animation plays and +10 points are added
- Drops that reach the floor are removed

**Score:**
- +10 per water drop collision
- Committed to the global score when the scene exits (`FinalizeGame`)

---

## Mini-Games

All five mini-games run in sequence automatically after the main game. You cannot skip them or change their order.

---

### Mini-Game 1 — Arrow Simon Says

**Duration:** 20 seconds  
**Controls:** `↑` `↓` `←` `→`

Arrows are displayed on screen. Press the matching arrow key before the timer runs out. Red arrows score more; the game tracks correct and incorrect inputs.

**Scoring:** +10 per correct input, -10 per wrong input.

---

### Mini-Game 2 — Stop Sign Reaction

**Duration:** ~10 seconds  
**Controls:** `Space`

A stop sign alternates between **GO** and **STOP** signals.

- During **GO**: hold `Space` — releasing it during GO costs points
- During **STOP**: release `Space` — pressing it during STOP costs points

A grace period (`STOP_GRACE_PERIOD = 0.35s`) allows for the natural delay in releasing the key after a STOP signal.

---

### Mini-Game 3 — Robot Gaze Match

**Duration:** 30 seconds  
**Controls:** `↑` `↓` `←` `→`

A robot character displays a gaze direction with its eyes. Press the arrow key matching the direction the robot is looking.

**Scoring:** +10 correct, -10 wrong.

---

### Mini-Game 4 — Shape Memory (図形記憶)

**Duration:** 10 seconds  
**Controls:** `←` `→` to select, `Enter` to confirm

A sequence of 5 shapes is shown for 3 seconds:

| Symbol | Shape |
|---|---|
| ■ | Square (四角) — Cyan |
| ▲ | Triangle (三角) — Green |
| X | Cross (バツ) — Red |
| ● | Circle (丸) — Yellow |

After the display period, reproduce the sequence from memory. Use `←` / `→` to cycle through the four shapes and `Enter` to confirm each one.

**Scoring:**
- +10 per correct shape in sequence
- Time bonus: `remaining_seconds × 10` if the full sequence is entered correctly

**Penalties:**
- A wrong input ends the round immediately (screen shake effect)
- Time expiring before completing the sequence = no time bonus

---

### Mini-Game 5 — Typing Challenge

**Duration:** Untimed (completes when the text is finished or auto-advances)  
**Controls:** Keyboard

A block of text is displayed. Type it character by character. 

- Completed lines turn **green**
- The current character is highlighted in **yellow**
- Future characters are shown in **grey**

**Tips:**
- There is no backspace — accuracy matters more than speed
- The robot animations at the bottom cycle while you type

---

## Name Entry

After all five mini-games, enter your **class code** and **nickname**:

- Maximum 20 characters each
- `Backspace` to delete
- `Enter` to confirm each field
- Spaces are allowed in nicknames

Your score is then saved to `rankings.txt`.

---

## Rankings

Scores are loaded from `rankings.txt`, sorted from highest to lowest, and displayed with an animated scan-line effect.

The top scores for each class code are shown. Press any key to return to the title screen.

---

## Grading

Your final grade is shown on the result screen after the main game (if you press `Enter` to end early) or is calculated at the end of all mini-games and stored with your ranking.

| Grade | Score Required |
|---|---|
| S | ≥ 2,000 |
| A | ≥ 1,500 |
| B | ≥ 1,000 |
| C | ≥ 500 |
| D | < 500 |

---

## Tips for High Score

1. **Main game:** Stay aggressive — colliding with water drops is the primary scoring event
2. **Arrow game:** React quickly; wrong inputs penalize as much as correct ones reward
3. **Stop Sign:** The grace period is only 0.35 seconds — practice the timing
4. **Shape Memory:** The sequence is always length 5; memorize the *positions*, not just individual shapes
5. **Typing:** Accuracy over speed — there is no backspace recovery
