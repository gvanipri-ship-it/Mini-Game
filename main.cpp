// ═══════════════════════════════════════════════════════════
//  Mini Game Collection – main.cpp
//  Entry point: shows the main menu and dispatches to the
//  selected game or instructions screen.
//
//  Games included:
//    1. Tic Tac Toe  (two-player, console-based)
//    2. Snake Game   (single-player, real-time)
//
//  Build:
//    g++ -std=c++17 -o MiniGames main.cpp src/menu.cpp \
//        src/tictactoe.cpp src/snake.cpp
// ═══════════════════════════════════════════════════════════

#include "include/menu.h"
#include "include/tictactoe.h"
#include "include/snake.h"

int main() {
    Menu      menu;
    bool      running = true;

    while (running) {
        int choice = menu.show();

        switch (choice) {
            case 1: {
                // Launch Tic Tac Toe
                TicTacToe game;
                game.run();
                break;
            }
            case 2: {
                // Launch Snake Game
                SnakeGame game;
                game.run();
                break;
            }
            case 3:
                // Show instructions for both games
                menu.showInstructions();
                break;

            case 4:
                // Exit
                clearScreen();
                std::cout << Color::BOLD << Color::GREEN
                          << "\n  Thanks for playing! Goodbye!\n\n"
                          << Color::RESET;
                running = false;
                break;
        }
    }

    return 0;
}
