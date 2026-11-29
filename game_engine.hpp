/**
 * @file game_engine.hpp
 * Project: SnakeGame
 * Author: Dumitru Moscaliuc
 * Year: 2026
 * @brief Declară bucla principală și starea jocului.
 */
#pragma once

#include <memory>

#include "apple.hpp"
#include "abstract_painter.hpp"
#include "board.hpp"
#include "direction.hpp"
#include "painter.hpp"
#include "score_storage.hpp"
#include "snake.hpp"

/** Coordonează inputul, mutarea, coliziunile, desenarea și scorurile. */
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
    /** Construiește o sesiune Snake cu dimensiunea standard a tablei. */
    GameEngine();
    /** Inițializează generatorul aleator și poziția mărului. */
    void Init();
    /** Mișcă șarpele automat și citește continuu comenzile jucătorului. */
    void Run();
};

