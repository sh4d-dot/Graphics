# NEON DISTRICT - Endless Cyberpunk Runner

A beginner-friendly 2D endless runner made with C++17 and SFML 3.1. The game is drawn with simple shapes, so no external images, fonts, or sound files are required.

## How to play

- **Space / W / Up Arrow:** Jump.
- **R or Space:** Restart after game over.
- **Esc:** Quit.

Stay alive, jump over the neon barriers, and collect energy orbs. The run continues until you lose all three lives.

## Game features

- A sci-fi player character built from simple SFML shapes.
- Obstacles continuously spawn and move toward the player.
- The city skyline scrolls in parallax layers, while road markings rush past beneath the player.
- The environment and running animation accelerate as the player reaches higher levels.
- Three lives. Hitting an obstacle costs one life.
- Collect glowing energy orbs for bonus points.
- Earn bonus points by passing obstacles.
- The score increases while you survive.
- A new level begins every 15 seconds.
- Each level increases obstacle speed and spawn frequency, up to a speed limit.
- Neon city skyline, animated rain, glowing ground, and a custom shape-based HUD.
- Restart the run without closing the program.

## Requirements (Windows / MSYS2 UCRT64)

Install the required packages from the **MSYS2 UCRT64** terminal:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-sfml mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-gdb
```

Do not mix the `mingw64` and `ucrt64` environments. This project is configured for `C:\\msys64\\ucrt64`.

## Build and run from VS Code PowerShell

Open the folder that contains this `CMakeLists.txt`. Then run:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_MAKE_PROGRAM=C:/msys64/ucrt64/bin/ninja.exe -DCMAKE_C_COMPILER=C:/msys64/ucrt64/bin/gcc.exe -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe -DCMAKE_PREFIX_PATH=C:/msys64/ucrt64
cmake --build build
$env:PATH = "C:\\msys64\\ucrt64\\bin;" + $env:PATH
.\\build\\NeonDistrict.exe
```

If you change compilers or generator after configuring, delete the `build` folder and run the configure command again.

## VS Code

The `.vscode` folder includes UCRT64 IntelliSense settings, a GDB launch configuration, and a build task. After the first successful configure, use **Ctrl+Shift+B** to build and **F5** to build and launch with the debugger.

## Code notes

The game logic is kept in one source file to make it easier to follow for a beginner. The main parts are separated into small functions:

- `drawBackground`: draws the city, rain, and ground.
- `drawPlayer`: draws the sci-fi character from shapes.
- `addObstacle` and `addOrb`: create objects during the run.
- `drawHud`: displays score, level, lives, and bonus points.
- `resetGame`: resets the game after a game over.

The player uses a simple vertical velocity and gravity calculation. Obstacle collisions use SFML's rectangle intersection check. The seven-segment number display is also drawn from rectangles, so the project does not need a font asset.
