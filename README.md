# Spaceship Action! 🚀

A 2D side-scrolling space shooter alike game built in **C++** using the **SFML** library. Made as a first-semester project at AGH University of Science and Technology.

---

## Gameplay

- Control a player and shoot incoming enemies (zombies) moving from right to left
- Enemies spawn continuously with random HP (1–3)
- Score points by destroying enemies — more HP = more points
- Game ends when an enemy reaches and collides with the player

**Controls:**
| Key | Action |
|-----|--------|
| W / A / S / D | Move up / left / down / right |
| Left Mouse Button | Shoot |

---

## Project Structure

```
Projekt1.cpp          # main source file
strzelec.png          # player sprite
zombie.png            # enemy sprite
bron.png              # bullet sprite
OpenSans-Italic.ttf   # font for score and HP display
```

---

## Building & Running

### Requirements
- C++17 compiler (MSVC, GCC, Clang)
- [SFML 2.6](https://www.sfml-dev.org/download.php) — Simple and Fast Multimedia Library

### Windows (Visual Studio)
1. Download SFML 2.6 for your compiler from https://www.sfml-dev.org/download.php
2. In Visual Studio project properties:
   - **C/C++ → Additional Include Directories** → add `SFML/include`
   - **Linker → Additional Library Directories** → add `SFML/lib`
   - **Linker → Additional Dependencies** → add:
     ```
     sfml-graphics.lib
     sfml-window.lib
     sfml-system.lib
     sfml-audio.lib
     sfml-network.lib
     ```
3. Copy SFML `.dll` files to the folder with your `.exe`
4. Place all asset files (`*.png`, `*.ttf`) in the same folder as the `.exe`

### Linux / GCC
```bash
g++ Projekt1.cpp -o spaceship -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio -lsfml-network
./spaceship
```

---

## Classes

**`Gracz`** — player character
- Stores sprite, HP (max 10), and a vector of active bullets
- Movement clamped to window bounds

**`Przeciwnik`** — enemy
- Spawns on the right edge at a random Y position
- Random HP between 1–3, moves left at 6px/frame

**`Pocisk`** — bullet
- Spawned at player position on left click
- Moves right at 20px/frame, deleted on hit or when off-screen

---

## Author

**Filip Różański**
AGH University of Science and Technology, Kraków
Computational Engineering, 1st semester

GitHub: [@FilipRozz](https://github.com/FilipRozz)
