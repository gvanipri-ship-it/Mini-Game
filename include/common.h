#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>

// ANSI color codes for colored console output
namespace Color {
    const std::string RESET   = "\033[0m";
    const std::string RED     = "\033[31m";
    const std::string GREEN   = "\033[32m";
    const std::string YELLOW  = "\033[33m";
    const std::string BLUE    = "\033[34m";
    const std::string MAGENTA = "\033[35m";
    const std::string CYAN    = "\033[36m";
    const std::string WHITE   = "\033[37m";
    const std::string BOLD    = "\033[1m";
}

// Clears the console screen (cross-platform)
inline void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Pauses execution until the user presses Enter
inline void pauseScreen() {
    std::cout << "\n" << Color::YELLOW << "Press Enter to continue..." << Color::RESET;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

// Draws a horizontal divider line
inline void drawLine(char ch = '=', int length = 50) {
    std::cout << Color::CYAN;
    for (int i = 0; i < length; i++) std::cout << ch;
    std::cout << Color::RESET << "\n";
}

#endif // COMMON_H
