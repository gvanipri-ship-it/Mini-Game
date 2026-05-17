# 🎮 Mini Game Collection — C++ Console Games

A professional, beginner-friendly **C++ console-based mini game collection** featuring **Tic Tac Toe** and **Snake Game**. Built as a college mini project to demonstrate core C++ programming concepts including OOP, loops, arrays, functions, and conditional logic.

---

## 📋 Table of Contents

- [Features](#-features)
- [Project Structure](#-project-structure)
- [Technologies Used](#-technologies-used)
- [How to Compile and Run](#-how-to-compile-and-run)
- [Sample Gameplay](#-sample-gameplay)
- [Learning Outcomes](#-learning-outcomes)
- [Future Improvements](#-future-improvements)

---

## ✨ Features

### 🏠 Main Menu
- Animated ASCII art welcome banner
- Colour-coded console output (ANSI escape codes)
- Navigate to either game, view instructions, or exit

### ❌⭕ Tic Tac Toe
- **Two-player mode** — Player X vs Player O
- Dynamic 3×3 board rendered after every move
- Input validation (out-of-range and occupied cells)
- Win detection for all rows, columns, and diagonals
- Draw detection when all 9 cells are filled
- Replay option after each game

### 🐍 Snake Game
- Real-time snake movement via **W/A/S/D** keys (arrow keys on Windows)
- Random food spawning that avoids the snake body
- Score tracking (+10 per food eaten)
- **Increasing speed** — frame delay decreases every 3 points
- Collision detection with walls and the snake's own body
- Game Over screen with final score and replay option
- Quit mid-game with **Q**

---

## 📁 Project Structure

```
MiniGameCollection/
│
├── main.cpp                  # Entry point – main menu dispatcher
│
├── include/
│   ├── common.h              # Shared utilities (colors, clearScreen, etc.)
│   ├── menu.h                # Menu class declaration
│   ├── tictactoe.h           # TicTacToe class declaration
│   └── snake.h               # SnakeGame class declaration + Point/Direction
│
├── src/
│   ├── menu.cpp              # Menu class implementation
│   ├── tictactoe.cpp         # TicTacToe class implementation
│   └── snake.cpp             # SnakeGame class implementation
│
├── Makefile                  # Build with make (Linux/macOS/MinGW)
├── CMakeLists.txt            # CMake build configuration
└── README.md                 # This file
```

---

## 🛠 Technologies Used

| Technology | Purpose |
|---|---|
| **C++17** | Core language |
| **OOP (Classes)** | `TicTacToe`, `SnakeGame`, `Menu` classes |
| **STL `<vector>`** | Dynamic snake body storage |
| **ANSI Escape Codes** | Coloured console output |
| **`<conio.h>` / POSIX termios** | Non-blocking keyboard input for Snake |
| **`<ctime>` / `rand()`** | Random food placement |
| **Makefile + CMake** | Cross-platform build system |

---

## 🚀 How to Compile and Run

### Prerequisites
- A C++17-compatible compiler: **GCC 7+**, **Clang 5+**, or **MSVC 2017+**
- `make` (optional, for Makefile builds)
- `cmake` (optional, for CMake builds)

---

### Option 1 — Single Command (Recommended)

```bash
g++ -std=c++17 -Wall -O2 -o MiniGames main.cpp src/menu.cpp src/tictactoe.cpp src/snake.cpp
./MiniGames
```

**Windows (MinGW):**
```cmd
g++ -std=c++17 -Wall -O2 -o MiniGames.exe main.cpp src/menu.cpp src/tictactoe.cpp src/snake.cpp
MiniGames.exe
```

---

### Option 2 — Using Make

```bash
make
./MiniGames
```

Clean build artifacts:
```bash
make clean
```

---

### Option 3 — Using CMake

```bash
mkdir build && cd build
cmake ..
cmake --build .
./MiniGames        # Linux/macOS
MiniGames.exe      # Windows
```

---

## 🎮 Sample Gameplay

### Main Menu
```
****************************************************
*                                                  *
*        ██████╗  █████╗ ███╗   ███╗███████╗       *
*       ...                                        *
****************************************************
         Welcome to the Mini Game Collection!
****************************************************

  Please choose an option:

  [1]  Play Tic Tac Toe
  [2]  Play Snake Game
  [3]  View Instructions
  [4]  Exit

  Enter your choice (1-4):
```

### Tic Tac Toe Board
```
========================================
          TIC TAC TOE
========================================

       Col 1   Col 2   Col 3

  Row 1   X  |  .  |  .
          ----+-----+----
  Row 2   .  |  O  |  .
          ----+-----+----
  Row 3   .  |  .  |  X
```

### Snake Game
```
########################################
#                                      #
#          *                           #
#                                      #
#      @ooo                            #
#                                      #
########################################
  Score: 10   Speed level: 1   [W/A/S/D] Move   [Q] Quit
```

---

## 📚 Learning Outcomes

By studying and building this project, you will understand:

1. **Object-Oriented Programming** — Encapsulating game state and behaviour inside classes
2. **Game Loop Design** — The classic input → update → render cycle
3. **Array & Vector Usage** — 2D arrays for the Tic Tac Toe board; `std::vector` for the snake body
4. **Input Validation** — Handling invalid or out-of-range user input gracefully
5. **Collision Detection** — Checking boundary and self-intersection conditions
6. **Modular Code Organisation** — Splitting code across `.h` / `.cpp` files
7. **Cross-Platform Development** — Conditional compilation for Windows vs POSIX systems
8. **Console Rendering** — ANSI escape codes for colour and cursor positioning

---

## 🔮 Future Improvements

- [ ] **AI opponent** for Tic Tac Toe (Minimax algorithm)
- [ ] **High score persistence** — save scores to a file
- [ ] **Pause / Resume** in Snake Game
- [ ] **Difficulty selector** — Easy / Medium / Hard for Snake
- [ ] **Sound effects** using platform audio APIs
- [ ] **Multiplayer Snake** on the same keyboard
- [ ] **Larger board sizes** for Snake
- [ ] **Leaderboard** with player names

---

## 👨‍💻 Author

Built as a college mini project to demonstrate C++ programming fundamentals.  
Feel free to fork, star ⭐, and contribute!

---

## 📄 License

This project is open-source and available under the [MIT License](LICENSE).
