#include "../include/menu.h"

// ─────────────────────────────────────────────
//  Menu::displayBanner
//  Prints the ASCII art welcome banner.
// ─────────────────────────────────────────────
void Menu::displayBanner() const {
    clearScreen();
    drawLine('*', 52);
    std::cout << Color::BOLD << Color::CYAN;
    std::cout << "*                                                  *\n";
    std::cout << "*        ██████╗  █████╗ ███╗   ███╗███████╗       *\n";
    std::cout << "*       ██╔════╝ ██╔══██╗████╗ ████║██╔════╝       *\n";
    std::cout << "*       ██║  ███╗███████║██╔████╔██║█████╗         *\n";
    std::cout << "*       ██║   ██║██╔══██║██║╚██╔╝██║██╔══╝         *\n";
    std::cout << "*       ╚██████╔╝██║  ██║██║ ╚═╝ ██║███████╗       *\n";
    std::cout << "*        ╚═════╝ ╚═╝  ╚═╝╚═╝     ╚═╝╚══════╝       *\n";
    std::cout << "*                                                  *\n";
    std::cout << "*          ███████╗ ██████╗ ███╗   ██╗███████╗     *\n";
    std::cout << "*          ╚══███╔╝██╔═══██╗████╗  ██║██╔════╝     *\n";
    std::cout << "*            ███╔╝ ██║   ██║██╔██╗ ██║█████╗       *\n";
    std::cout << "*           ███╔╝  ██║   ██║██║╚██╗██║██╔══╝       *\n";
    std::cout << "*          ███████╗╚██████╔╝██║ ╚████║███████╗     *\n";
    std::cout << "*          ╚══════╝ ╚═════╝ ╚═╝  ╚═══╝╚══════╝     *\n";
    std::cout << "*                                                  *\n";
    std::cout << Color::RESET;
    drawLine('*', 52);
    std::cout << Color::YELLOW
              << "         Welcome to the Mini Game Collection!\n"
              << Color::RESET;
    drawLine('*', 52);
    std::cout << "\n";
}

// ─────────────────────────────────────────────
//  Menu::show
//  Renders the main menu and returns a validated
//  choice in the range [1, 4].
// ─────────────────────────────────────────────
int Menu::show() const {
    displayBanner();

    std::cout << Color::BOLD << Color::GREEN
              << "  Please choose an option:\n\n"
              << Color::RESET;
    std::cout << Color::WHITE
              << "  [1]  " << Color::YELLOW << "Play Tic Tac Toe\n" << Color::RESET;
    std::cout << Color::WHITE
              << "  [2]  " << Color::YELLOW << "Play Snake Game\n"  << Color::RESET;
    std::cout << Color::WHITE
              << "  [3]  " << Color::YELLOW << "View Instructions\n" << Color::RESET;
    std::cout << Color::WHITE
              << "  [4]  " << Color::RED    << "Exit\n"             << Color::RESET;
    std::cout << "\n";
    drawLine('-', 52);

    int choice = 0;
    while (true) {
        std::cout << Color::CYAN << "  Enter your choice (1-4): " << Color::RESET;
        std::cin >> choice;

        // Clear any bad input state
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << Color::RED << "  Invalid input. Please enter a number.\n" << Color::RESET;
            continue;
        }

        if (choice >= 1 && choice <= 4) break;

        std::cout << Color::RED << "  Please enter a number between 1 and 4.\n" << Color::RESET;
    }

    return choice;
}

// ─────────────────────────────────────────────
//  Menu::showInstructions
//  Displays how-to-play text for both games.
// ─────────────────────────────────────────────
void Menu::showInstructions() const {
    clearScreen();
    drawLine('=', 52);
    std::cout << Color::BOLD << Color::CYAN
              << "              GAME INSTRUCTIONS\n"
              << Color::RESET;
    drawLine('=', 52);

    // ── Tic Tac Toe ──────────────────────────
    std::cout << "\n" << Color::BOLD << Color::YELLOW
              << "  TIC TAC TOE\n" << Color::RESET;
    drawLine('-', 52);
    std::cout << Color::WHITE
              << "  * Two players take turns: Player X and Player O.\n"
              << "  * Enter the row (1-3) and column (1-3) to place\n"
              << "    your mark on the board.\n"
              << "  * The first player to get 3 marks in a row\n"
              << "    (horizontal, vertical, or diagonal) wins!\n"
              << "  * If all 9 squares are filled with no winner,\n"
              << "    the game is a draw.\n"
              << "  * After each game you can choose to play again.\n"
              << Color::RESET;

    // ── Snake Game ───────────────────────────
    std::cout << "\n" << Color::BOLD << Color::YELLOW
              << "  SNAKE GAME\n" << Color::RESET;
    drawLine('-', 52);
    std::cout << Color::WHITE
              << "  * Use W/A/S/D keys to move the snake:\n"
              << "      W = Up    S = Down\n"
              << "      A = Left  D = Right\n"
              << "  * Eat the food (*) to grow and earn points.\n"
              << "  * Avoid hitting the walls or your own body.\n"
              << "  * The snake speeds up as your score increases.\n"
              << "  * After Game Over you can choose to play again.\n"
              << Color::RESET;

    std::cout << "\n";
    drawLine('=', 52);
    pauseScreen();
}
