# NEON DISTRICT - Cyberpunk Platformer

A small 2D side-scrolling platform game made with C++17 and SFML 3.1. It uses simple shapes, so it does not need downloaded sprites, sound files, or fonts.

## Features

- Move left and right with A/D or the arrow keys.
- Jump with Space, W, or Up Arrow.
- Land on rooftops and floating platforms.
- A camera follows the player through a multi-screen level.
- Collect glowing energy orbs.
- Three energy points; falling off the level costs one and returns you to the start.
- Neon city skyline, rain, parallax buildings, and a small HUD.
- Press H to hide/show the on-screen control hints. Press Esc to quit.

## Requirements (Windows / MSYS2 UCRT64)

Install the required packages from the **MSYS2 UCRT64** terminal:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-sfml mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-gdb
```

Do not mix the `mingw64` and `ucrt64` environments. This project is configured for `C:\msys64\ucrt64`.

## Build and run from VS Code PowerShell

Open the folder that contains this `CMakeLists.txt`. Then run:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_MAKE_PROGRAM=C:/msys64/ucrt64/bin/ninja.exe -DCMAKE_C_COMPILER=C:/msys64/ucrt64/bin/gcc.exe -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe -DCMAKE_PREFIX_PATH=C:/msys64/ucrt64
cmake --build build
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
.\build\NeonDistrict.exe
```

If you change compilers or generator after configuring, delete the `build` folder and run the configure command again.

## VS Code

The `.vscode` folder includes UCRT64 IntelliSense settings, a GDB launch configuration, and a build task. After the first successful configure, use **Ctrl+Shift+B** to build and **F5** to build and launch with the debugger.

## Notes

This is a beginner-friendly first playable version. The player is drawn from rectangles rather than an animated sprite sheet. Collision is intentionally kept simple and uses axis-aligned rectangles.
