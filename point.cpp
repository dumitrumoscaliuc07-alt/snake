#include "point.hpp"

Point::Point(int xValue, int yValue) : x(xValue), y(yValue) {}

Point::Point(const Point& other) : x(other.x), y(other.y) {}

Point Point::operator=(const Point& other)
{
    x = other.x;
    y = other.y;
    return *this;
}

bool Point::operator==(const Point& other) const
{
    return x == other.x && y == other.y;
}

std::istream& operator>>(std::istream& in, Point& point)
{
    int x = 0;
    int y = 0;
    if (in >> x >> y) {
        point = Point(x, y);
    }
    return in;
}

std::ostream& operator<<(std::ostream& out, const Point& point)
{
    return out << point.x << ' ' << point.y;
}
