#ifndef ROBOT_GAME_LEVELS_RANDOM_LEVEL_BUILDER_HPP_
#define ROBOT_GAME_LEVELS_RANDOM_LEVEL_BUILDER_HPP_

#include "entities/RobotPresets.hpp"
#include "game/Difficulty.hpp"
#include "levels/Level.hpp"
#include "utils/RandomGenerator.hpp"
#include <set>
#include <vector>

class RandomLevelBuilder {
public:
	Level build(int levelNumber, const Difficulty& difficulty);

private:
	RandomGenerator random_;
	RobotPresets presets_;

	Field generateField(int size, int statusChancePercent);
	std::set<Point> findReachable(const Field& field, Point start) const;
	std::vector<Point> pickCells(const std::set<Point>& cells, Point start, int minDistance,
		int maxDistance) const;
	Point takeRandomPoint(std::vector<Point>& points);
	void placeFactories(Field& field, const std::set<Point>& reachable, Point start, int count,
		int enemyRank, int spawnInterval);
	void placeRobots(Field& field, std::vector<Point> cells, int count, int enemyRank,
		bool hostile);
};

#endif
