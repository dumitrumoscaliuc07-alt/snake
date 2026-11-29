#pragma once

#include "apple.hpp"
#include "board.hpp"
#include "direction.hpp"
#include "painter.hpp"
#include "snake.hpp"

class GameEngine {
    Board _board;
    Snake _snake;
    Apple _apple;
    Direction _direction;
    Painter _painter;
    bool _gameOver;
    int _score;

    void Draw();
    void ReadInput();
    void Update();
    void PlaceApple();

public:
    GameEngine();
    void Init();
    void Run();
};
