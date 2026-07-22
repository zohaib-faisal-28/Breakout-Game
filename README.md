# Breakout
A classic Breakout arcade game I built in C++ from scratch using SFML 3. The game includes custom collision handling, ball physics, power-ups, score tracking, and a Minecraft-inspired pixel art GUI.

## What it can do
- Complete Breakout gameplay with paddle, ball, and brick mechanics
- Custom collision detection for:
  - Ball and walls
  - Ball and paddle
  - Ball and bricks
  - Power-up collection
- Ball physics with directional bouncing based on paddle position
- Brick destruction system with score tracking
- Three-life system with game over and win conditions
- Random power-up drops from destroyed bricks
- Temporary power-ups:
    - Enlarge paddle powerup
    - Slow ball powerup
- Minecraft-inspired pixel UI and background
- Sound effects for bouncing, brick destruction, losing lives, winning, and game over

## Still working on
- Multiple levels with different brick patterns
- More power-ups(e.g. multiple balls, extra life)
- Particle effects
- High score saving
- Better animations
- Improved game menu and settings

## Before you build this
You'll need:

- CMake (3.16 or newer)
- GCC 14.2.0, specifically the WinLibs MinGW UCRT build — get it from https://winlibs.com (this  has to match the SFML build below exactly, or it won't link)
- SFML 3.0.2, GCC 14.2.0 MinGW (SEH) UCRT 64-bit — get it from https://www.sfml-dev.org/download/sfml/3.0.2/

Make sure SFML is configured correctly with your compiler.

## How to build it
```bash
git clone <your-repo-url>
cd chess-engine
cmake -B build -G "MinGW Makefiles"
cmake --build build
```
Everything you need (the exe, SFML's dlls, the assets folder) ends up together inside `build/`. Then just run:

```bash 
./build/ChessGUI.exe
```

Make sure the `assets` folder stays with the executable so the game can load textures, fonts, and audio files.

## Assets you need
Drop these into the `assets` folder before running:

- Images:
  - `background.jpg` - Game background
  - `brick.png` - Brick texture
  - `heart.png` - Life icons

- Font:
  - `Minecraftia-Regular.ttf`

- Audio:
  - `blipSelect.wav` - Ball bounce
  - `hitHurt.wav` - Brick destroyed
  - `gameOver.wav` - Game over
  - `youWin.wav` - Win sound
  - `lostLife.wav` - Lost life

**Main Screen**

![MainScreen](assets/Screenshots/MainScreen.png)

**Gameplay**

![Gameplay](assets/Screenshots/Gameplay.png)

**GameOver**

![GameOver](assets/Screenshots/GameOver.png)

**Win Screen**

![WinScreen](assets/Screenshots/WinningScreen.png)

## Folder layout
```
breakout/
   src/            source files
   assets/         textures, fonts, background image, audio files
   build/          compiled files
   sfml/           SFML library (not included in repository)
   .vscode/        VS Code build configuration
   .gitignore
   README.md
```