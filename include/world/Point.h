#pragma once

#include "core/Direction.h"

struct Point
{
    int x;
    int y;
    Point movedBy(Direction direction) const;
    int distanceTo(const Point& other) const;

    bool operator==(const Point& other) const;
    bool operator!=(const Point& other) const;
    bool operator<(const Point& other) const;

};
