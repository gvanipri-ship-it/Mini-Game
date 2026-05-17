#include "../include/tictactoe.h"

// ─────────────────────────────────────────────
//  Constructor
// ─────────────────────────────────────────────
TicTacToe::TicTacToe() {
    resetBoard();
}

// ─────────────────────────────────────────────
//  resetBoard
//  Fills every cell with a space and resets
//  the turn counter and starting player.
// ─────────────────────────────────────────────
void TicTacToe::resetBoard() {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            board[r][c] = ' ';

    currentPlayer = 'X';
    moveCount     = 0;
}

// ─────────────────────────────────────────────
//  displayBoard
//  Renders the 3x3 board with row/column labels
//  and colour-coded X / O marks.
// ─────────────────────────────────────────────
void TicTacToe::displayBoard() const {
    clearScreen();
    drawLine('=', 40);
    std::cout << Color::BOLD << Color::CYAN
              << "          TIC TAC TOE\n" << Color::RESET;
    drawLine('=', 40);

    // Column header
    std::cout << Color::YELLOW
              << "\n       Col 1   Col 2   Col 3\n\n"
              << Color::RESET;

    for (int r = 0; r < 3; r++) {
        std::cout << Color::YELLOW << "  Row " << (r + 1) << "  ";
        std::cout << Color::RESET;

        for (int c = 0; c < 3; c++) {
            std::cout << " ";

            // Colour X red, O blue, empty white
            if (board[r][c] == 'X')
                std::cout << Color::RED << Color::BOLD << " X " << Color::RESET;
            else if (board[r][c] == 'O')
                std::cout << Color::BLUE << Color::BOLD << " O " << Color::RESET;
            else
                std::cout << Color::WHITE << " . " << Color::RESET;

            if (c < 2) std::cout << Color::CYAN << "|" << Color::RESET;
        }
        std::cout << "\n";

        // Row separator
        if (r < 2) {
            std::cout << "          ";
            std::cout << Color::CYAN << "----+-----+----\n" << Color::RESET;
        }
    }
    std::cout << "\n";
    drawLine('-', 40);
}

// ─────────────────────────────────────────────
//  isCellValid
//  Returns true if (row, col) is in bounds and
//  the cell has not already been taken.
// ─────────────────────────────────────────────
bool TicTacToe::isCellValid(int row, int col) const {
    if (row < 0 || row > 2 || col < 0 || col > 2) {
        std::cout << Color::RED
                  << "  Out of range! Row and column must be 1-3.\n"
                  << Color::RESET;
        return false;
    }
    if (board[row][col] != ' ') {
        std::cout << Color::RED
                  << "  That cell is already taken! Choose another.\n"
                  << Color::RESET;
        return false;
    }
    return true;
}

// ─────────────────────────────────────────────
//  getPlayerMove
//  Prompts the current player for a row and
//  column, validates the input, and places the
//  mark on the board.  Returns false only if
//  input is completely unreadable (shouldn't
//  happen in normal play).
// ─────────────────────────────────────────────
bool TicTacToe::getPlayerMove(int &row, int &col) {
    while (true) {
        std::cout << Color::BOLD;
        if (currentPlayer == 'X')
            std::cout << Color::RED;
        else
            std::cout << Color::BLUE;

        std::cout << "  Player " << currentPlayer
                  << Color::RESET << " – enter row and column (e.g. 2 3): ";

        if (!(std::cin >> row >> col)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << Color::RED << "  Invalid input. Please enter two numbers.\n"
                      << Color::RESET;
            continue;
        }

        // Convert 1-based user input to 0-based indices
        row--; col--;

        if (isCellValid(row, col)) {
            board[row][col] = currentPlayer;
            moveCount++;
            return true;
        }
    }
}

// ─────────────────────────────────────────────
//  checkWin
//  Returns true if the current player has three
//  marks in any row, column, or diagonal.
// ─────────────────────────────────────────────
bool TicTacToe::checkWin() const {
    char p = currentPlayer;

    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == p && board[i][1] == p && board[i][2] == p) return true;
        if (board[0][i] == p && board[1][i] == p && board[2][i] == p) return true;
    }

    // Check diagonals
    if (board[0][0] == p && board[1][1] == p && board[2][2] == p) return true;
    if (board[0][2] == p && board[1][1] == p && board[2][0] == p) return true;

    return false;
}

// ─────────────────────────────────────────────
//  checkDraw
//  Returns true when all 9 cells are filled
//  and no winner has been found.
// ─────────────────────────────────────────────
bool TicTacToe::checkDraw() const {
    return moveCount == 9;
}

// ─────────────────────────────────────────────
//  switchPlayer
//  Toggles between 'X' and 'O'.
// ─────────────────────────────────────────────
void TicTacToe::switchPlayer() {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

// ─────────────────────────────────────────────
//  displayWinner
//  Congratulates the winning player.
// ─────────────────────────────────────────────
void TicTacToe::displayWinner() const {
    drawLine('*', 40);
    std::cout << Color::BOLD << Color::GREEN
              << "  🎉  Player " << currentPlayer << " wins!  🎉\n"
              << Color::RESET;
    drawLine('*', 40);
}

// ─────────────────────────────────────────────
//  displayDraw
//  Announces a draw.
// ─────────────────────────────────────────────
void TicTacToe::displayDraw() const {
    drawLine('*', 40);
    std::cout << Color::BOLD << Color::YELLOW
              << "  It's a draw! Well played, both players.\n"
              << Color::RESET;
    drawLine('*', 40);
}

// ─────────────────────────────────────────────
//  displayInstructions
//  Quick reminder shown at the start of a game.
// ─────────────────────────────────────────────
void TicTacToe::displayInstructions() const {
    std::cout << Color::CYAN
              << "  How to play: Enter row (1-3) then column (1-3).\n"
              << "  Player X goes first.\n\n"
              << Color::RESET;
}

// ─────────────────────────────────────────────
//  run
//  Main game loop with replay support.
// ─────────────────────────────────────────────
void TicTacToe::run() {
    char playAgain = 'y';

    while (playAgain == 'y' || playAgain == 'Y') {
        resetBoard();
        displayBoard();
        displayInstructions();

        bool gameFinished = false;

        // ── Turn loop ──────────────────────────
        while (!gameFinished) {
            int row, col;
            getPlayerMove(row, col);
            displayBoard();

            if (checkWin()) {
                displayWinner();
                gameFinished = true;
            } else if (checkDraw()) {
                displayDraw();
                gameFinished = true;
            } else {
                switchPlayer();
            }
        }

        // ── Replay prompt ──────────────────────
        std::cout << "\n" << Color::YELLOW
                  << "  Play again? (y/n): " << Color::RESET;
        std::cin >> playAgain;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << Color::GREEN
              << "\n  Thanks for playing Tic Tac Toe!\n\n"
              << Color::RESET;
}
