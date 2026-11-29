/**
 * @file point.hpp
 * Project: SnakeGame
 * Author: Dumitru Moscaliuc
 * Year: 2026
 * @brief Coordonatele întregi ale unui punct de pe tablă.
 */
#pragma once

#include <iostream>

/** Reprezintă o poziție pe grila jocului. */
struct Point {
    /** Coordonata orizontală. */
    int x;
    /** Coordonata verticală. */
    int y;

    /** Construiește un punct cu coordonatele date. */
    Point(int x = 0, int y = 0);
    /** Copiază coordonatele altui punct. */
    Point(const Point& other);
    /** Înlocuiește coordonatele acestui punct. */
    Point operator=(const Point& other);
    /** Compară coordonatele celor două puncte. */
    bool operator==(const Point& other) const;
};

/** Citește coordonatele x și y dintr-un flux. */
std::istream& operator>>(std::istream& in, Point& point);
/** Scrie coordonatele x și y într-un flux. */
std::ostream& operator<<(std::ostream& out, const Point& point);
