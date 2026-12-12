# BlockWorld

A 3D game prototype made with C++ and raylib.

## Controls

- `W`, `A`, `S`, `D`: move
- `Space`: jump
- `Left Ctrl`: descend
- `F5`: switch between first-person and third-person view
- `F1`: pause
- Left mouse button: break a block
- Right mouse button: place a stone block

## Terrain

The world is divided into 16-by-16 block chunks. FastNoiseLite generates the terrain heights. Regular terrain ranges from approximately 15 to 45 blocks, with an average near 30. Mountain areas reach heights of 70–80 blocks.

## Building

On Windows, run `build-VisualStudio2026.bat` and open the generated solution, or use `build-MinGW-W64.bat` with MinGW-W64 installed.
