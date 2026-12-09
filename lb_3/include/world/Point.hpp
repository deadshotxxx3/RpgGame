#ifndef ROBOT_GAME_WORLD_POINT_HPP_
#define ROBOT_GAME_WORLD_POINT_HPP_

#include <cstdlib>
#include <string>

struct Point {
	int x;
	int y;

	bool operator==(const Point& other) const {
		return x == other.x && y == other.y;
	}

	bool operator!=(const Point& other) const {
		return !(*this == other);
	}

	bool operator<(const Point& other) const {
		if (y != other.y) {
			return y < other.y;
		}
		return x < other.x;
	}

	Point operator+(const Point& other) const {
		return Point{x + other.x, y + other.y};
	}

	std::string toString() const {
		return "(" + std::to_string(x) + "," + std::to_string(y) + ")";
	}

	int distanceTo(const Point& other) const {
		return std::abs(x - other.x) + std::abs(y - other.y);
	}
};

#endif
