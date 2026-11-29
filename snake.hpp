#pragma once

#include <vector>

#include "apple.hpp"
#include "direction.hpp"
#include "point.hpp"

class Snake {
    std::vector<Point> _body;

public:
    Snake();
    Snake(const Point& position);
    void Move(Direction direction);
    int GetSize() const;
    Point GetPosition() const;
    const std::vector<Point>& GetBody() const;
    bool IsAt(const Point& position) const;
    void Eat(const Apple& apple);
};
