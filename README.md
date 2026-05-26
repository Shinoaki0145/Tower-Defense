# Tower Defense

A Windows console-based tower defense game written in C++.

## Features
- Animated, image-based console rendering via `stb_image`
- Multiple tower types (basic, explosive, poison/fire, slow)
- Multiple enemy themes and wave progression
- In-game shop, pause menu, and sound toggle
- Save/load system and leaderboard records

## Tech Stack
- C++ (MSVC, Visual Studio project)
- Windows console + Win32 APIs (`Windows.h`, `conio.h`)
- `winmm.lib` for sound
- `Shcore.lib` for display scaling helpers

## Requirements
- Windows 10/11
- Visual Studio 2022 (MSVC v143 toolset)

## Build and Run (Visual Studio)
1. Open `TowerDefense.sln` in Visual Studio 2022.
2. Select `Debug|x64` (or `Release|x64`).
3. Set **TowerDefense** as the startup project.
4. Run with **Ctrl+F5** (or **F5**).

## Gameplay Controls
### Main menu
- **Arrow keys**: move selection
- **Enter**: confirm/select

### Name input popup
- **A-Z / 0-9**: type player name (max 10 chars)
- **Backspace**: delete character
- **Enter**: confirm
- **Esc**: cancel

### Pre-wave placement phase
- **Arrow keys**: move placement cursor
- **Enter**: place tower, then choose its direction
- **S**: open shop
- **P**: start wave (after placing at least one tower)
- **Esc**: pause

### Shop
- **Arrow keys**: navigate items/buttons
- **Enter**: buy tower / open info / continue

### During level
- **Esc**: open pause menu (resume, sound toggle, exit/save)

## Save Files and Assets
- Runtime assets are loaded from `TowerDefense/data/`.
- Save and leaderboard files are read/written under `TowerDefense/records/`.
- If `TowerDefense/records/` does not exist on your machine, create it before running.

## Project Structure
- `TowerDefense/main.cpp`: entry point
- `TowerDefense/Game.*`: main menu and game startup flow
- `TowerDefense/level.*`: level lifecycle, combat loop, pause/save logic
- `TowerDefense/tower*`, `bullet*`, `enemy*`, `wave*`: gameplay systems
- `TowerDefense/UI.*`, `TowerDefense/console.*`: rendering and console utilities
- `TowerDefense/sound.*`: audio playback
- `TowerDefense/data/`: game assets (images/sounds)
