# Screenshots Guide

Add your screenshots and GIFs to this folder, then update the image references in the root `README.md`.

---

## Required Screenshots

Capture these specific moments for the best portfolio presentation:

| Filename | What to Capture | When |
|---|---|---|
| `title.png` | Title screen with robot animation visible | Idle on title screen |
| `game.png` | Main game mid-action — player and at least one enemy on screen | During gameplay |
| `kioku.png` | Shape memory: the 3-second sequence display phase | Immediately after countdown |
| `typing.png` | Typing game in progress — some lines green, one yellow | Mid-game |
| `rankings.png` | Rankings screen with at least 3 entries | After entering a score |
| `result.png` | Result screen showing score and grade letter | After completing game |

---

## Recommended: Animated GIF

A GIF of a full 15–30 second run is the single most impactful thing you can add to the README.

**Free tools:**
- [ScreenToGif](https://www.screentogif.com/) — lightweight, Windows-native, direct to GIF
- [ShareX](https://getsharex.com/) — full-featured, GIF and MP4 output

**Recommended settings:**
- Frame rate: 15fps (smaller file than 30fps, still smooth)
- Size: keep the console at its default size (don't resize during recording)
- Duration: title screen → main game start → at least one collision → end

**After capturing:**
1. Save as `demo.gif` in this folder
2. Add to README.md below the badges section:

```markdown
<div align="center">
  <img src="docs/screenshots/demo.gif" alt="Gameplay demo" width="700"/>
</div>
```

---

## Screenshot Sizing

For the comparison table in README.md, all screenshots should be roughly the same dimensions. The Windows console at default size produces approximately **800×400 px** screenshots on a 1080p monitor.

If your screenshots are different sizes, you can constrain them in Markdown:

```markdown
| Title | Game | Shape Memory |
|:---:|:---:|:---:|
| <img src="docs/screenshots/title.png" width="250"/> | <img src="docs/screenshots/game.png" width="250"/> | <img src="docs/screenshots/kioku.png" width="250"/> |
```

---

## Taking Screenshots on Windows

1. Run the game (`Ctrl+F5` from Visual Studio)
2. Navigate to the scene you want to capture
3. Press `Win+Shift+S` (Snipping Tool) or `PrtScn`
4. Save to this folder with the filename from the table above
