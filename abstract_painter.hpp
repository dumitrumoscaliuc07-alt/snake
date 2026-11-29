/**
 * @file abstract_painter.hpp
 * Project: SnakeGame
 * Author: Dumitru Moscaliuc
 * Year: 2026
 * @brief Declară interfața abstractă pentru afișarea jocului.
 */
#pragma once

#include <string>
#include <vector>

#include "point.hpp"

/** Interfață implementată de orice componentă care afișează jocul. */
struct AbstractPainter {
    /** Destructor virtual pentru distrugerea sigură prin interfață. */
    virtual ~AbstractPainter() {}
    /** Afișează rândurile imaginii jocului. */
    virtual void DrawImage(const std::vector<std::string>& image) = 0;
    /** Afișează un mesaj asociat poziției cerute. */
    virtual void WriteText(const Point& position, const std::string& text) = 0;
};
