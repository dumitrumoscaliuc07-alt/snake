#pragma once

#include <memory>
#include <vector>

#include "apple.hpp"
#include "abstract_painter.hpp"
#include "board.hpp"
#include "direction.hpp"
#include "painter.hpp"
#include "snake.hpp"

class GameEngine {
    Board _board;
    Snake _snake;
    Apple _apple;
    Direction _direction;
    std::unique_ptr<AbstractPainter> _painter;
    bool _gameOver;
    int _score;
    std::vector<int> _highScores;

    void Draw();
    void ReadInput();
    void Update();
    void PlaceApple();
    void LoadScores();
    void RecordScore();

public:
    GameEngine();
    void Init();
    void Run();
};
