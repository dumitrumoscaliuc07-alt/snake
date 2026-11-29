#include "snake.hpp"

#include <algorithm>

Snake::Snake() : Snake(Point(10, 10)) {}

Snake::Snake(const Point& position)
{
    _body.push_back(position);
    _body.push_back(Point(position.x - 1, position.y));
    _body.push_back(Point(position.x - 2, position.y));
}

void Snake::Move(Direction direction)
{
    Point head = GetPosition();
    switch (direction) {
    case Direction::Top:
        --head.y;
        break;
    case Direction::Bottom:
        ++head.y;
        break;
    case Direction::Left:
        --head.x;
        break;
    case Direction::Right:
        ++head.x;
        break;
    }

    _body.push_front(head);
    if (!_body.empty()) {
        _body.pop_back();
    }
}

int Snake::GetSize() const
{
    return static_cast<int>(_body.size());
}

Point Snake::GetPosition() const
{
    return _body.empty() ? Point() : _body.front();
}

const std::deque<Point>& Snake::GetBody() const
{
    return _body;
}

bool Snake::IsAt(const Point& position) const
{
    return std::find(_body.begin(), _body.end(), position) != _body.end();
}

void Snake::Eat(const Apple& apple)
{
    const Point food = apple.GetPosition();
    const Point head = GetPosition();
    if (food.x == head.x && food.y == head.y && !_body.empty()) {
        _body.push_back(_body.back());
    }
}
