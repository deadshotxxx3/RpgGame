#ifndef ROBOT_GAME_ABILITIES_I_ABILITY_HPP_
#define ROBOT_GAME_ABILITIES_I_ABILITY_HPP_

#include "abilities/AbilityType.hpp"
#include "world/Point.hpp"
#include <string>
#include <vector>

class Field;

class IAbility {
public:
	virtual ~IAbility() = default;

	virtual AbilityType getType() const = 0;
	virtual std::string getDescription() const = 0;
	virtual std::vector<int> getParameters() const = 0;
	virtual int getEnergyCost() const = 0;
	virtual bool needsTarget() const = 0;

	virtual bool use(Field& field, Point user, Point target) = 0;
	virtual void upgrade() = 0;
};

#endif
