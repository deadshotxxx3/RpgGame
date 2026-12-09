#ifndef ROBOT_GAME_WORLD_CELL_GENERATOR_HPP_
#define ROBOT_GAME_WORLD_CELL_GENERATOR_HPP_

#include "statuses/StatusType.hpp"
#include "utils/RandomGenerator.hpp"
#include "world/Cell.hpp"
#include <vector>

class CellGenerator {
public:
	explicit CellGenerator(int statusChancePercent);

	Cell generate();

private:
	int statusChancePercent_;
	RandomGenerator random_;

	int generateCost();
	std::vector<StatusType> generateStatuses();
};

#endif
