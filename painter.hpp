/**
 * @file painter.hpp
 * Project: SnakeGame
 * Author: Dumitru Moscaliuc
 * Year: 2026
 * @brief Declară afișarea jocului în consolă.
 */
#pragma once

#include "abstract_painter.hpp"

/** Desenează imaginea și mesajele în fluxul standard de ieșire. */
class Painter : public AbstractPainter {
public:
    /** Afișează fiecare rând al tablei. */
    void DrawImage(const std::vector<std::string>& image) override;
    /** Afișează text în consolă. */
    void WriteText(const Point& position, const std::string& text) override;
};
