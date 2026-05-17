#include "../include/snake.h"

// Platform-specific headers for non-blocking keyboard input
#ifdef _WIN32
  #include <conio.h>
  #include <windows.h>
#else
  #include <termios.h>
  #include <unistd.h>
  #include <fcntl.h>
  #include <sys/select.h>
#endif

// ─────────────────────────────────────────────
//  Platform helpers
//  kbhit()  – returns 1 if a key is waiting
//  getch()  – reads one character without echo
// ─────────────────────────────────────────────
int SnakeGame::kbhit() const {
#ifdef _WIN32
    return ::_kbhit();
#else
    // POSIX: use select() with zero timeout
    struct timeval tv = {0, 0};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    return select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv);
#endif
}

int SnakeGame::getch() const {
#ifdef _WIN32
    return ::_getch();
#else
    // POSIX: switch terminal to raw mode, read one byte, restore
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}

// ─────────────────────────────────────────────
//  Constructor
// ─────────────────────────────────────────────
SnakeGame::SnakeGame() {
    srand(static_cast<unsigned int>(time(nullptr)));
    resetGame();
}

// ─────────────────────────────────────────────
//  resetGame
//  Initialises the snake at the centre of the
//  board, spawns the first food item, and
//  resets score / direction / game-over flag.
// ─────────────────────────────────────────────
void SnakeGame::resetGame() {
    snake.clear();

    // Start with a 3-segment snake in the middle
    int midX = WIDTH  / 2;
    int midY = HEIGHT / 2;
    snake.push_back({midX,     midY});
    snake.push_back({midX - 1, midY});
    snake.push_back({midX - 2, midY});

    dir      = Direction::RIGHT;
    score    = 0;
    gameOver = false;

    spawnFood();
}

// ─────────────────────────────────────────────
//  spawnFood
//  Places food at a random cell that is not
//  currently occupied by the snake body.
// ─────────────────────────────────────────────
void SnakeGame::spawnFood() {
    Point candidate;
    bool  valid = false;

    while (!valid) {
        // Keep food 1 cell away from the border
        candidate.x = 1 + rand() % (WIDTH  - 2);
        candidate.y = 1 + rand() % (HEIGHT - 2);

        valid = true;
        for (const auto& seg : snake) {
            if (seg == candidate) { valid = false; break; }
        }
    }
    food = candidate;
}

// ─────────────────────────────────────────────
//  collidesWithWall
//  Returns true if point p is outside the
//  playable area (the border counts as a wall).
// ─────────────────────────────────────────────
bool SnakeGame::collidesWithWall(const Point& p) const {
    return p.x <= 0 || p.x >= WIDTH - 1 ||
           p.y <= 0 || p.y >= HEIGHT - 1;
}

// ─────────────────────────────────────────────
//  collidesWithSelf
//  Returns true if point p overlaps any segment
//  of the snake body (excluding the head itself
//  which hasn't moved yet).
// ─────────────────────────────────────────────
bool SnakeGame::collidesWithSelf(const Point& p) const {
    // Start from index 1 to skip the current head position
    for (size_t i = 1; i < snake.size(); i++) {
        if (snake[i] == p) return true;
    }
    return false;
}

// ─────────────────────────────────────────────
//  getDelay
//  Returns the frame delay in milliseconds.
//  Starts at 150 ms and decreases by 5 ms for
//  every 3 points scored, down to a minimum of
//  50 ms (fast mode).
// ─────────────────────────────────────────────
int SnakeGame::getDelay() const {
    int delay = 150 - (score / 3) * 5;
    return (delay < 50) ? 50 : delay;
}

// ─────────────────────────────────────────────
//  processInput
//  Reads a key (if available) and updates the
//  direction.  Prevents 180-degree reversals.
// ─────────────────────────────────────────────
void SnakeGame::processInput() {
    if (!kbhit()) return;

    int key = getch();

    // On Windows arrow keys send two bytes (224 + code)
#ifdef _WIN32
    if (key == 224) {
        key = getch();
        switch (key) {
            case 72: if (dir != Direction::DOWN)  dir = Direction::UP;    break;
            case 80: if (dir != Direction::UP)    dir = Direction::DOWN;  break;
            case 75: if (dir != Direction::RIGHT) dir = Direction::LEFT;  break;
            case 77: if (dir != Direction::LEFT)  dir = Direction::RIGHT; break;
        }
        return;
    }
#endif

    // WASD controls (case-insensitive)
    switch (key) {
        case 'w': case 'W':
            if (dir != Direction::DOWN)  dir = Direction::UP;    break;
        case 's': case 'S':
            if (dir != Direction::UP)    dir = Direction::DOWN;  break;
        case 'a': case 'A':
            if (dir != Direction::RIGHT) dir = Direction::LEFT;  break;
        case 'd': case 'D':
            if (dir != Direction::LEFT)  dir = Direction::RIGHT; break;
        case 'q': case 'Q':
            gameOver = true; break;  // Quit shortcut
    }
}

// ─────────────────────────────────────────────
//  update
//  Advances the snake by one step:
//    1. Compute new head position.
//    2. Check collisions.
//    3. If food eaten → grow + spawn new food.
//    4. Otherwise → remove tail segment.
// ─────────────────────────────────────────────
void SnakeGame::update() {
    Point newHead = snake.front();

    switch (dir) {
        case Direction::UP:    newHead.y--; break;
        case Direction::DOWN:  newHead.y++; break;
        case Direction::LEFT:  newHead.x--; break;
        case Direction::RIGHT: newHead.x++; break;
    }

    // Collision checks
    if (collidesWithWall(newHead) || collidesWithSelf(newHead)) {
        gameOver = true;
        return;
    }

    // Move: insert new head at front
    snake.insert(snake.begin(), newHead);

    if (newHead == food) {
        // Snake grows – don't remove tail
        score += 10;
        spawnFood();
    } else {
        // Normal move – remove tail
        snake.pop_back();
    }
}

// ─────────────────────────────────────────────
//  render
//  Draws the entire board to the console.
//  Uses ANSI escape "\033[H" to move the cursor
//  to the top-left without clearing (reduces
//  flicker compared to system("cls")).
// ─────────────────────────────────────────────
void SnakeGame::render() const {
    // Move cursor to top-left
    std::cout << "\033[H";

    // ── Top border ────────────────────────────
    std::cout << Color::CYAN;
    for (int x = 0; x < WIDTH; x++) std::cout << '#';
    std::cout << Color::RESET << "\n";

    // ── Rows ──────────────────────────────────
    for (int y = 1; y < HEIGHT - 1; y++) {
        std::cout << Color::CYAN << '#' << Color::RESET;

        for (int x = 1; x < WIDTH - 1; x++) {
            Point p = {x, y};

            if (p == snake.front()) {
                // Snake head
                std::cout << Color::GREEN << Color::BOLD << '@' << Color::RESET;
            } else if (p == food) {
                // Food
                std::cout << Color::RED << Color::BOLD << '*' << Color::RESET;
            } else {
                // Check if this cell is a body segment
                bool isBody = false;
                for (size_t i = 1; i < snake.size(); i++) {
                    if (snake[i] == p) { isBody = true; break; }
                }
                if (isBody)
                    std::cout << Color::GREEN << 'o' << Color::RESET;
                else
                    std::cout << ' ';
            }
        }

        std::cout << Color::CYAN << '#' << Color::RESET << "\n";
    }

    // ── Bottom border ─────────────────────────
    std::cout << Color::CYAN;
    for (int x = 0; x < WIDTH; x++) std::cout << '#';
    std::cout << Color::RESET << "\n";

    // ── HUD ───────────────────────────────────
    std::cout << Color::YELLOW << Color::BOLD
              << "  Score: " << score
              << "   Speed level: " << (score / 30) + 1
              << "   [W/A/S/D] Move   [Q] Quit"
              << Color::RESET << "          \n";
}

// ─────────────────────────────────────────────
//  displayInstructions
//  Brief reminder shown before the game starts.
// ─────────────────────────────────────────────
void SnakeGame::displayInstructions() const {
    clearScreen();
    drawLine('=', 50);
    std::cout << Color::BOLD << Color::CYAN
              << "              SNAKE GAME\n" << Color::RESET;
    drawLine('=', 50);
    std::cout << Color::WHITE
              << "\n  Controls:\n"
              << "    W = Up    S = Down    A = Left    D = Right\n"
              << "    Arrow keys also work on Windows.\n"
              << "    Q = Quit current game\n\n"
              << "  Eat [*] to grow and score points.\n"
              << "  Avoid walls (#) and your own body.\n"
              << "  Speed increases every 30 points.\n\n"
              << Color::RESET;
    drawLine('=', 50);
    pauseScreen();
}

// ─────────────────────────────────────────────
//  displayGameOver
//  Shows the final score and a game-over banner.
// ─────────────────────────────────────────────
void SnakeGame::displayGameOver() const {
    std::cout << "\n";
    drawLine('*', 50);
    std::cout << Color::BOLD << Color::RED
              << "                  GAME OVER!\n" << Color::RESET;
    std::cout << Color::YELLOW
              << "           Final Score: " << score << "\n"
              << Color::RESET;
    drawLine('*', 50);
}

// ─────────────────────────────────────────────
//  run
//  Main game loop with replay support.
// ─────────────────────────────────────────────
void SnakeGame::run() {
    displayInstructions();

    char playAgain = 'y';

    while (playAgain == 'y' || playAgain == 'Y') {
        resetGame();

        // Clear screen once before the game loop starts
        clearScreen();

        // ── Game loop ──────────────────────────
        while (!gameOver) {
            processInput();
            update();
            if (!gameOver) render();

            // Frame delay (platform-specific sleep)
#ifdef _WIN32
            Sleep(getDelay());
#else
            usleep(getDelay() * 1000);
#endif
        }

        // Show final board state then game-over screen
        render();
        displayGameOver();

        // ── Replay prompt ──────────────────────
        std::cout << "\n" << Color::YELLOW
                  << "  Play again? (y/n): " << Color::RESET;
        std::cin >> playAgain;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << Color::GREEN
              << "\n  Thanks for playing Snake!\n\n"
              << Color::RESET;
}
