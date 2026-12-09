#ifndef ROBOT_GAME_WORLD_VISIBILITY_MAP_HPP_
#define ROBOT_GAME_WORLD_VISIBILITY_MAP_HPP_

#include "world/Point.hpp"
#include <vector>

class Field;

class VisibilityMap {
public:
	VisibilityMap(int width, int height);

	void update(Point observerPosition, int visionRadius, const Field& field);

	bool isCurrentlyVisible(Point position) const;
	bool isKnownImpassable(Point position) const;

private:
	int width_;
	int height_;
	std::vector<std::vector<bool>> currentlyVisible_;
	std::vector<std::vector<bool>> knownImpassable_;

	bool isWithinBounds(Point position) const;
};

#endif
