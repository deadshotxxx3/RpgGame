#include "world/Point.h"
#include <cmath>


bool Point::operator==(const Point& other) const {
    return x == other.x && y == other.y;
}

bool Point::operator!=(const Point& other) const {
    return !(*this == other);
}

Point Point::movedBy(Direction direction) const{
    Point newPoint = *this;
    if (direction == Direction::UP) newPoint.y += 1;
    else if (direction == Direction::DOWN) newPoint.y -= 1;
    else if (direction == Direction::RIGHT) newPoint.x += 1;
    else newPoint.x -= 1;
    return newPoint;
}

int Point::distanceTo(const Point& other) const{
   return std::abs(x - other.x) + std::abs(y - other.y);
}

bool Point::operator<(const Point& other) const {
    if (y != other.y) return y < other.y;
    return x < other.x;
}