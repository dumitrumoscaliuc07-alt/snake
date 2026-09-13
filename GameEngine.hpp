#pragma once
#include <deque>

struct Position {
    int x;
    int y;
};

enum class Direction {
    Up,
    Down,
    Left,
    Right
};

class GameEngine {
public:
    void update();
    void reset();
    bool isGameOver() const;

private:
    std::deque<Position> snake;
    Position food;
    Direction direction;
    int score = 0;
    bool gameOver = false;
};