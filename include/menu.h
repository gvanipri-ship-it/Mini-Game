#ifndef MENU_H
#define MENU_H

#include "common.h"

// ─────────────────────────────────────────────
//  Menu class
//  Handles the main welcome screen and top-level
//  navigation between games and instructions.
// ─────────────────────────────────────────────
class Menu {
public:
    // Displays the main menu and returns the
    // user's validated choice (1-4).
    int show() const;

    // Displays combined instructions for both games.
    void showInstructions() const;

private:
    void displayBanner() const;
};

#endif // MENU_H
