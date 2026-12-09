#ifndef ROBOT_GAME_WORLD_CELL_HPP_
#define ROBOT_GAME_WORLD_CELL_HPP_

#include "statuses/StatusType.hpp"
#include "world/TypeCell.hpp"
#include <vector>

class Cell {
public:
	Cell();
	Cell(TypeCell typeCell, int cost, const std::vector<StatusType>& statuses);

	bool isPassable() const { return typeCell_ == TypeCell::PASSABLE; }
	int getCost() const { return cost_; }

	bool hasStatuses() const { return !statuses_.empty(); }
	int getStatusCount() const { return static_cast<int>(statuses_.size()); }
	const std::vector<StatusType>& getStatuses() const { return statuses_; }
	void removeStatus(int index);

private:
	TypeCell typeCell_;
	int cost_;
	std::vector<StatusType> statuses_;
};

#endif
