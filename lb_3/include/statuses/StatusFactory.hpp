#ifndef ROBOT_GAME_STATUSES_STATUS_FACTORY_HPP_
#define ROBOT_GAME_STATUSES_STATUS_FACTORY_HPP_

#include "items/ItemFactory.hpp"
#include "statuses/IStatus.hpp"
#include "statuses/StatusType.hpp"
#include "utils/RandomGenerator.hpp"
#include <memory>
#include <vector>

class StatusFactory {
public:
	std::unique_ptr<IStatus> createCellStatus(StatusType type);
	std::unique_ptr<IStatus> createRandom();
	std::unique_ptr<IStatus> restore(StatusType type, const std::vector<int>& parameters) const;

private:
	ItemFactory itemFactory_;
	RandomGenerator random_;
};

#endif
