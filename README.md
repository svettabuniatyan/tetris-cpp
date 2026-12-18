# Tetris — C++ & Qt

A C++ implementation of the classic Tetris game, featuring both a console-based interface and a neon-themed graphical user interface built with Qt Widgets.

This project was developed as part of a C++ university course project, demonstrating object-oriented programming, game logic implementation, file handling and graphical interface integration.

## Features

- All seven standard Tetromino shapes
- Piece movement and clockwise rotation
- Collision detection and boundary checking
- Automatic piece falling
- Hard drop and ghost piece preview
- Next piece preview
- Multiple line clearing
- Score and level progression
- Increasing game speed
- Persistent high score
- Pause, resume and restart functionality
- Game over detection
- Neon-themed graphical interface
- Main menu and interactive game instructions

## Technologies Used

| Technology | Purpose |
|------------|---------|
| C++17 | Core game implementation |
| Qt Widgets | Graphical user interface |
| CMake | Build configuration |
| Windows API | Console management |
| Standard Library | File handling, timing and random generation |

## Project Architecture

The project provides two interfaces that share the same underlying game logic.

- **Console version** — A terminal-based implementation using keyboard input and text-based rendering.
- **Qt version** — A graphical implementation featuring a retro neon design, pixel art and interactive menus.

Both versions use the same core classes to ensure consistent gameplay.

## Project Structure

| File | Description |
|------|-------------|
| `board.h / board.cpp` | Game board management and line clearing |
| `piece.h / piece.cpp` | Tetromino representation and rotation |
| `game.h / game.cpp` | Game state, scoring and progression |
| `gameLogic.h / gameLogic.cpp` | Movement, collision detection and piece generation |
| `input.h / input.cpp` | Keyboard input handling |
| `console.h / console.cpp` | Console cursor management |
| `consoleRun.cpp` | Console game loop |
| `draw.cpp` | Console rendering |
| `main.cpp` | Console application entry point |
| `qt/main.cpp` | Qt application entry point |
| `qt/gameWindow.h / gameWindow.cpp` | Graphical interface and event handling |
| `qt/sky.h` | Custom graphical elements and pixel art |
| `CMakeLists.txt` | Build configuration |

## Controls

| Key | Action |
|-----|--------|
| A / ← | Move left |
| D / → | Move right |
| S / ↓ | Move down |
| W / ↑ | Rotate clockwise |
| Space | Hard drop |
| P | Pause / Resume |
| R | Restart |
| Q | Quit |
| Esc | Menu / Continue (Qt only) |

## Scoring System

| Cleared Lines | Points |
|---------------|--------|
| 1 | 100 |
| 2 | 300 |
| 3 | 500 |
| 4 | 800 |

The game starts at level 1. Every 10 cleared lines increases the level and reduces the automatic falling interval until the minimum interval of 80 milliseconds is reached.

The highest score is stored locally in `highscore.txt`.

## Build and Run

### Requirements

- C++17 compatible compiler
- CMake 3.16 or higher
- Qt 5.15 or Qt 6 for the graphical version
- Windows for the console version

### Qt Creator

1. Open `CMakeLists.txt` in Qt Creator.
2. Select a compatible Desktop Qt kit.
3. Configure the project.
4. Select the desired executable.
5. Build and run the application.

### Command Line

```bash
cmake -S . -B build
cmake --build build
```

### Available Executables

| Executable | Description |
|------------|-------------|
| `tetris_console` | Windows console version |
| `tetris_qt` | Qt graphical version |

### Console-Only Build

The console version can also be built independently on Windows without Qt.

```bash
cmake -S . -B build-console -DTETRIS_BUILD_QT=OFF
cmake --build build-console
```

## Development Process

The project was initially developed as a standalone console application in C++.

The core game mechanics, board management, piece manipulation, collision detection, scoring system and console interface were implemented during the first stage of development.

In the second stage, a Qt-based graphical interface was integrated with the existing C++ implementation.

The commit history preserves both development stages.

### Original Console Implementation

The original standalone console version, prior to Qt integration,
is available in the initial commit.

[View the original console implementation](https://github.com/svettabuniatyan/tetris-cpp/tree/f1cd820)

This version contains the original C++ implementation without
Qt-specific modifications.

## AI Assistance

AI assistance was used to develop the Qt graphical interface, visual design and integration with the existing C++ game logic, as permitted by the course requirements.

The original console implementation and core game mechanics were developed independently by the author, with AI assistance also used for code review and minor refinements.

## Author

**Sveta Buniatyan**

C++ Course Project  
2026
