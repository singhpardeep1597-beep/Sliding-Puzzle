# Sliding Puzzle

A 2D sliding puzzle game built in C++ with raylib.

![Sliding Puzzle gameplay](gameplay.gif)

## How to play

Click a tile beside the empty space to slide it. Arrange 1 to 8 or A to H in order, with the empty space at the bottom right. Use the ABC/123 button to change labels mid-game, or Shuffle to start again.

## Run on Windows

Download and extract the repository ZIP, then open `SlidingPuzzle.exe`.

## Build from source

Open `SlidingPuzzle.slnx` in Visual Studio 2026 with the C++ desktop workload. The x64 project uses raylib from vcpkg. Install it with `vcpkg install raylib:x64-windows`, then build and run.
