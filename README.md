# Tetris - C++ & Raylib

A fully functional, classic Tetris clone built from scratch using C++ and the Raylib graphics library. 

This project was developed to practice Object-Oriented Programming (OOP) principles, focusing on clean architecture, state management, and class inheritance.

## 🎮 Features
* **Complete Game Loop:** Includes a Main Menu, active gameplay state, and a Game Over screen.
* **Classic Mechanics:** Line clearing, score tracking, dynamic level progression, and increasing drop speeds.
* **Quality of Life:** Includes a "Ghost Piece" (shadow) to show where blocks will land and a "Next Block" preview panel.
* **Custom UI:** Features a dynamic gradient background and floating UI panels.

## 🧠 Architecture & OOP Design
This game relies heavily on Object-Oriented principles to keep the codebase modular and maintainable:
* **Inheritance & Polymorphism:** A base `Block` class handles universal mechanics (movement, rotation, collision data). Specific tetrominos (like `IBlock`, `ZBlock`, `OBlock`) inherit from this base class to define their unique shapes and initial spawn offsets.
* **Encapsulation:** The `Grid` class strictly manages the 20x10 playfield, handling row clearing and cell validation internally, while the `Game` class acts as the central controller bridging the blocks, the grid, and user input.
* **State Management:** An `enum class GameState` cleanly routes the application logic between the menu, active gameplay, and game over sequences without messy nested conditionals.

## 🛠️ Tech Stack
* **Language:** C++
* **Graphics/Audio:** Raylib (v5.5)

## 🚀 How to Run Locally
To compile and run this game, you will need a C++ compiler (like GCC or MSVC) and Raylib configured on your system.

1. Clone this repository.
2. Ensure `raylib.h` and the required Raylib binaries are correctly linked in your build environment.
3. Keep the `2000.mp3` audio file in the same directory as your compiled executable.
4. Compile `main.cpp` and run!
