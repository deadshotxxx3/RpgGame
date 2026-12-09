#include "world/VisibilityMap.hpp"
#include "world/Field.hpp"
#include <stdexcept>

VisibilityMap::VisibilityMap(int width, int height)
	: width_(width), height_(height),
	currentlyVisible_(height, std::vector<bool>(width, false)),
	knownImpassable_(height, std::vector<bool>(width, false)) {
	if (width <= 0 || height <= 0) {
		throw std::invalid_argument("VisibilityMap: размеры должны быть > 0");
	}
}

void VisibilityMap::update(Point observerPosition, int visionRadius, const Field& field) {
	for (int y = 0; y < height_; ++y) {
		for (int x = 0; x < width_; ++x) {
			Point cell{x, y};
			bool visible = observerPosition.distanceTo(cell) <= visionRadius;
			currentlyVisible_[y][x] = visible;

			if (visible && !field.isPassable(cell)) {
				knownImpassable_[y][x] = true;
			}
		}
	}
}

bool VisibilityMap::isCurrentlyVisible(Point position) const {
	return isWithinBounds(position) && currentlyVisible_[position.y][position.x];
}

bool VisibilityMap::isKnownImpassable(Point position) const {
	return isWithinBounds(position) && knownImpassable_[position.y][position.x];
}

bool VisibilityMap::isWithinBounds(Point position) const {
	return position.x >= 0 && position.x < width_ &&
		position.y >= 0 && position.y < height_;
}
