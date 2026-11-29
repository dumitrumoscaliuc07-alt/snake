#include "painter.hpp"

#include <iostream>

void Painter::DrawImage(const std::vector<std::string>& image)
{
    for (const std::string& row : image) {
        std::cout << row << '\n';
    }
}

void Painter::WriteText(const Point&, const std::string& text)
{
    std::cout << text;
}
