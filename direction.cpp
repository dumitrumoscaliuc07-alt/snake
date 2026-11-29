#include "direction.hpp"

std::ostream& operator<<(std::ostream& out, const Direction& direction)
{
    switch (direction) {
    case Direction::Top: return out << "Top";
    case Direction::Left: return out << "Left";
    case Direction::Right: return out << "Right";
    case Direction::Bottom: return out << "Bottom";
    }
    return out << "Unknown";
}
