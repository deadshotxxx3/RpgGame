#ifndef ROBOT_GAME_STATUSES_I_STATUS_HPP_
#define ROBOT_GAME_STATUSES_I_STATUS_HPP_

#include "statuses/StatusType.hpp"
#include <string>
#include <vector>

class Robot;

class IStatus {
public:
	virtual ~IStatus() = default;

	virtual StatusType getType() const = 0;
	virtual std::string getName() const = 0;
	virtual int getValue() const = 0;
	virtual std::vector<int> getParameters() const = 0;

	virtual void onApply(Robot& robot) = 0;
	virtual void stack(const IStatus& other) = 0;
	virtual void onTurnEnd(Robot& robot) = 0;
	virtual bool isExpired() const = 0;

	virtual bool blocksMovement() const = 0;
	virtual bool blocksAbility() const = 0;
	virtual int absorbDamage(int damage) = 0;
	virtual int getDamageBonus() const = 0;
};

#endif
