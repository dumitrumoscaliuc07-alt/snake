#pragma once

#include <string>
#include <vector>

#include "point.hpp"

struct AbstractPainter {
    virtual ~AbstractPainter() {}
    virtual void DrawImage(const std::vector<std::string>& image) = 0;
    virtual void WriteText(const Point& position, const std::string& text) = 0;
};
