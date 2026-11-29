#pragma once

#include <memory>

#include "apple.hpp"
#include "abstract_painter.hpp"
#include "board.hpp"
#include "direction.hpp"
#include "painter.hpp"
#include "score_storage.hpp"
#include "snake.hpp"

class GameEngine {
    Board _board;
    Snake _snake;
    Apple _apple;
    Direction _direction;
    std::unique_ptr<AbstractPainter> _painter;
    bool _gameOver;
    int _score;
    ScoreStorage _scoreStorage;

    void Draw();
    void ReadInput();
    void Update();
    void PlaceApple();
    void RecordScore();

public:
    GameEngine();
    void Init();
    void Run();
};
