#ifndef TICTACTOE_H
#define TICTACTOE_H

#include "common.h"

// ─────────────────────────────────────────────
//  TicTacToe class
//  Manages the full lifecycle of a Tic Tac Toe
//  game: board state, turns, win/draw detection,
//  and replay logic.
// ─────────────────────────────────────────────
class TicTacToe {
public:
    TicTacToe();

    // Entry point – runs the game loop including replay
    void run();

private:
    char board[3][3];   // 3x3 game board
    char currentPlayer; // 'X' or 'O'
    int  moveCount;     // tracks total moves made

    // ── Board helpers ──────────────────────────
    void resetBoard();
    void displayBoard() const;

    // ── Input & validation ─────────────────────
    bool getPlayerMove(int &row, int &col);
    bool isCellValid(int row, int col) const;

    // ── Game-state checks ──────────────────────
    bool checkWin()  const;
    bool checkDraw() const;

    // ── Turn management ────────────────────────
    void switchPlayer();

    // ── UI helpers ─────────────────────────────
    void displayInstructions() const;
    void displayWinner()       const;
    void displayDraw()         const;
};

#endif // TICTACTOE_H
