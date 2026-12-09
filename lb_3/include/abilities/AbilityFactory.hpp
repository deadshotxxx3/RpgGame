#ifndef ROBOT_GAME_ABILITIES_ABILITY_FACTORY_HPP_
#define ROBOT_GAME_ABILITIES_ABILITY_FACTORY_HPP_

#include "abilities/AbilityType.hpp"
#include "abilities/IAbility.hpp"
#include "utils/RandomGenerator.hpp"
#include <memory>
#include <vector>

class AbilityFactory {
public:
	std::unique_ptr<IAbility> create(AbilityType type) const;
	std::unique_ptr<IAbility> createEnemyAbility();
	std::unique_ptr<IAbility> restore(AbilityType type, const std::vector<int>& parameters) const;

private:
	RandomGenerator random_;
};

#endif
