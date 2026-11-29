#include "board.hpp"

Board::Board(int width, int height) : _width(width), _height(height) {}

Board::Board(const Board& other) : _width(other.GetWidth()), _height(other.GetHeight()) {}

int Board::GetWidth() const
{
    return _width;
}

int Board::GetHeight() const
{
    return _height;
}

Board Board::operator=(const Board& other)
{
    _width = other.GetWidth();
    _height = other.GetHeight();
    return *this;
}

bool Board::operator==(const Board& other) const
{
    return _width == other._width && _height == other._height;
}

std::istream& operator>>(std::istream& in, Board& board)
{
    int width = 0;
    int height = 0;
    if (in >> width >> height) {
        board = Board(width, height);
    }
    return in;
}

std::ostream& operator<<(std::ostream& out, const Board& board)
{
    return out << board.GetWidth() << ' ' << board.GetHeight();
}
