#pragma once

class Board {
    int _width;
    int _height;

public:
    Board(int width = 40, int height = 20);
    int GetWidth() const;
    int GetHeight() const;
};
