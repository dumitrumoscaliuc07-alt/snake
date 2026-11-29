/**
 * @file snake.hpp
 * Project: SnakeGame
 * Author: Dumitru Moscaliuc
 * Year: 2026
 * @brief Declară șarpele și segmentele lui de pe tablă.
 */
#pragma once

#include <deque>

#include "apple.hpp"
#include "direction.hpp"
#include "point.hpp"

/** Reprezintă corpul șarpelui, cu capul la începutul deque-ului. */
class Snake {
    std::deque<Point> _body;

public:
    /** Creează șarpele în poziția inițială. */
    Snake();
    /** Creează șarpele cu capul în poziția dată. */
    Snake(const Point& position);
    /** Mută capul și actualizează corpul în direcția cerută. */
    void Move(Direction direction);
    /** Întoarce numărul de segmente. */
    int GetSize() const;
    /** Întoarce poziția capului. */
    Point GetPosition() const;
    /** Întoarce corpul pentru citire fără copiere. */
    const std::deque<Point>& GetBody() const;
    /** Verifică dacă un segment ocupă poziția dată. */
    bool IsAt(const Point& position) const;
    /** Crește corpul dacă mărul este sub capul șarpelui. */
    void Eat(const Apple& apple);
};
