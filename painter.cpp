#include "painter.hpp"

#include <iostream>

void Painter::DrawImage(Point topLeft, Point bottomRight, char** image)
{
    for (int y = topLeft.y; y < bottomRight.y; ++y) {
        for (int x = topLeft.x; x < bottomRight.x; ++x) {
            std::cout << image[y][x];
        }
        std::cout << '\n';
    }
}

void Painter::WriteText(Point, char* text)
{
    std::cout << text;
}
