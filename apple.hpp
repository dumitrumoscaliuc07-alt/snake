/**
 * @file apple.hpp
 * Project: SnakeGame
 * Author: Dumitru Moscaliuc
 * Year: 2026
 * @brief Declară mărul și poziția lui pe tablă.
 */
#pragma once

#include <iostream>

#include "point.hpp"

/** Obiectul pe care șarpele îl poate mânca pentru a crește. */
class Apple {
    Point _position;

public:
    /** Creează un măr la poziția implicită (0, 0). */
    Apple();
    /** Creează un măr la poziția indicată. */
    Apple(const Point& position);
    /** Copiază poziția altui măr. */
    Apple(const Apple& other);
    /** Întoarce poziția mărului. */
    Point GetPosition() const;
    /** Înlocuiește poziția cu cea a altui măr. */
    Apple operator=(const Apple& other);
    /** Compară pozițiile celor două mere. */
    bool operator==(const Apple& other) const;
};

/** Citește poziția unui măr dintr-un flux. */
std::istream& operator>>(std::istream& in, Apple& apple);
/** Scrie poziția unui măr într-un flux. */
std::ostream& operator<<(std::ostream& out, const Apple& apple);
