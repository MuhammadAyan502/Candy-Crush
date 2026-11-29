# Candy Crush (PF Mini Term Project, CS 1002, Fall 2026)

A single-player Candy Crush game in C++ with a raylib window.

## Build
1. Visual Studio 2022, Console App project, one source file (`candy_crush.cpp`).
2. Project > Manage NuGet Packages > install **raylib**.
3. Set the build target to **Debug / x64** and press Ctrl+F5.
4. Do not include `<windows.h>` (it clashes with raylib).

## How to play
- Click a candy, then click a neighbouring candy to swap them.
- 3 or more in a line crush. 4 in a line makes a striped candy, 5 in a line a
  color bomb, an L or T shape a wrapped candy.
- Reach the target score within 20 moves. Press R after the game ends to play again.

## Code layout
Board data is stored in two parallel 2D arrays (`color`, `type`) plus a scratch
array (`mark`). Everything marks cells in `mark`, and one function clears them.

| Section | What it holds |
|---|---|
| 2. Board basics | fillBoard, swapCandies, markMatches |
| 3. Score, crush, gravity, refill | pointsFor, scoreMarked, crushMarked, applyGravity, refillBoard |
| 4. Special candies | makeSpecial, activateSpecials, bombSwap |
| 5. One whole turn | resolveBoard, playTurn, hasValidMove |
| 6. Drawing | candyColor, drawBoard |
| 7. main | menu, game loop, game over |

## Team
Muhammad Ayan 26L-2570
Saad Ahmed 26L-2551
Abdul Rafay 26L-2573

