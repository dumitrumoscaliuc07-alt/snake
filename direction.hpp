/**
 * @file direction.hpp
 * Project: SnakeGame
 * Author: Dumitru Moscaliuc
 * Year: 2026
 * @brief Definește direcțiile de deplasare ale șarpelui.
 */
#pragma once

#include <iostream>

/** Direcția curentă de deplasare. */
enum class Direction {
    Top,
    Left,
    Right,
    Bottom
};

/** Scrie numele direcției într-un flux. */
std::ostream& operator<<(std::ostream& out, const Direction& direction);
