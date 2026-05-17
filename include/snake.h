#ifndef SNAKE_H
#define SNAKE_H

#include "common.h"
#include <vector>

// ─────────────────────────────────────────────
//  Direction enum
//  Represents the four possible movement
//  directions for the snake.
// ─────────────────────────────────────────────
enum class Direction { UP, DOWN, LEFT, RIGHT };

// ─────────────────────────────────────────────
//  Point struct
//  A simple (x, y) coordinate used for the
//  snake body segments and food position.
// ─────────────────────────────────────────────
struct Point {
    int x, y;
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

// ─────────────────────────────────────────────
//  SnakeGame class
//  Manages the Snake game: board rendering,
//  snake movement, food spawning, collision
//  detection, scoring, and speed scaling.
// ─────────────────────────────────────────────
class SnakeGame {
public:
    // Board dimensions (columns × rows)
    static const int WIDTH  = 40;
    static const int HEIGHT = 20;

    SnakeGame();

    // Entry point – runs the game loop including replay
    void run();

private:
    std::vector<Point> snake;   // snake body; index 0 = head
    Point              food;    // current food position
    Direction          dir;     // current movement direction
    int                score;   // player score
    bool               gameOver;

    // ── Initialisation ─────────────────────────
    void resetGame();
    void spawnFood();

    // ── Core loop ──────────────────────────────
    void processInput();
    void update();
    void render() const;

    // ── Collision helpers ──────────────────────
    bool collidesWithWall(const Point& p) const;
    bool collidesWithSelf(const Point& p) const;

    // ── Speed helper ───────────────────────────
    // Returns delay in milliseconds; decreases as score grows
    int  getDelay() const;

    // ── UI helpers ─────────────────────────────
    void displayInstructions() const;
    void displayGameOver()     const;

    // ── Platform input ─────────────────────────
    // Non-blocking key check; returns 0 if no key pressed
    int  kbhit()  const;
    int  getch()  const;
};

#endif // SNAKE_H
