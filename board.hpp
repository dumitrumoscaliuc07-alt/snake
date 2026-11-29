/**
 * @file board.hpp
 * Project: SnakeGame
 * Author: Dumitru Moscaliuc
 * Year: 2026
 * @brief Declară dimensiunile tablei de joc.
 */
#pragma once

#include <iostream>

/** Păstrează lățimea și înălțimea tablei. */
class Board {
    int _width;
    int _height;

public:
    /** Construiește o tablă cu dimensiunile date. */
    Board(int width = 40, int height = 20);
    /** Copiază dimensiunile altei table. */
    Board(const Board& other);
    /** Întoarce lățimea tablei. */
    int GetWidth() const;
    /** Întoarce înălțimea tablei. */
    int GetHeight() const;
    /** Copiază dimensiunile altei table. */
    Board operator=(const Board& other);
    /** Compară dimensiunile celor două table. */
    bool operator==(const Board& other) const;
};

/** Citește lățimea și înălțimea dintr-un flux. */
std::istream& operator>>(std::istream& in, Board& board);
/** Scrie lățimea și înălțimea într-un flux. */
std::ostream& operator<<(std::ostream& out, const Board& board);
