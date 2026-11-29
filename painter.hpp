#pragma once

#include "abstract_painter.hpp"

class Painter : public AbstractPainter {
public:
    void DrawImage(const std::vector<std::string>& image) override;
    void WriteText(const Point& position, const std::string& text) override;
};
