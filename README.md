# Blockade

A two-player strategy board game for one computer, written in C++ with [raylib](https://www.raylib.com). It's my first video game.

![Blockade in the middle of a game](screenshot.png)

## About the original

[Blockade](https://en.wikipedia.org/wiki/Blockade_(board_game)) is a board game for two players, designed by Philip Slater in 1975. Lakeside published it in the United States, and in several European countries it was sold as *Cul-de-sac*, French for "dead end". It has been out of production for a long time. *Quoridor* is a similar, more modern game.

This is a fan-made version for learning, not an official one.

## Rules

**Goal:** be the first to get both your pawns onto the two cells where your opponent started. Those cells are marked in a faded colour.

- The board is 11 cells wide and 14 cells high.
- Each player has 2 pawns, 9 vertical walls (green) and 9 horizontal walls (blue).
- On your turn, move one pawn 1 or 2 cells, then place one wall.
- Pawns move up, down, left and right, and can't pass through walls.
- A wall is two cells long. Walls can't overlap or cross.
- When you have no walls left, you only move.

I had to decide two details myself:

- A jump goes in a straight line over one pawn and counts as one move.
- You can't place a wall that completely cuts a pawn off from its goal.

## Controls

| Input | Action |
|---|---|
| Left click | Select a pawn, or place a wall |
| Arrow keys | Move the selected pawn |
| Space | Stop after moving 1 cell |
| Right click | Turn the wall |
| R | Play again after someone wins |
| Esc | Quit |

The wall under the mouse is grey where you can place it and dark red where you can't.

## How to run it

You need CMake 3.24 or newer, a C++20 compiler and an internet connection for the first build, because CMake downloads raylib.

**CLion:** open the folder and press Run.

**Terminal:**

```
cmake -B build
cmake --build build
```

The game is then in the `build` folder, or in `build/Debug` with Visual Studio.

## How I made it

I wanted to get better at C++ and learn how games work before moving on to Unreal Engine. I built the game in small steps with help from Claude, an AI assistant that wrote much of the code and explained it as we went:

1. A window, a grid and one square that moves with the arrow keys
2. Four pawns, mouse selection and turns
3. Placing walls, with a preview under the mouse
4. Walls that block pawns
5. Jumping over pawns
6. Detecting the winner and restarting
7. Checking that no wall seals off a pawn

The last step was the most interesting one. Before a wall is placed, the game adds it to a copy of the board and runs a **depth-first search** from every pawn to its goals. If a pawn can't get there any more, the wall isn't allowed.

**What I learned**

- The game loop: update first, then draw, 60 times a second
- Turning grid cells into pixels and back
- Structs, functions, references and `std::vector`
- Keeping track of whose turn it is and what they can do
- Depth-first search on a grid

## Ideas for later

- Nicer graphics and sounds
- A start menu
- A computer opponent
