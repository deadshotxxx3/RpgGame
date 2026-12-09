#ifndef ROBOT_GAME_ABILITIES_HEAL_ABILITY_HPP_
#define ROBOT_GAME_ABILITIES_HEAL_ABILITY_HPP_

#include "abilities/IAbility.hpp"

class HealAbility : public IAbility {
public:
	HealAbility(int healAmount, int energyCost);

	AbilityType getType() const override { return AbilityType::HEAL; }
	std::string getDescription() const override;
	std::vector<int> getParameters() const override { return {healAmount_, energyCost_}; }
	int getEnergyCost() const override { return energyCost_; }
	bool needsTarget() const override { return false; }

	bool use(Field& field, Point user, Point target) override;
	void upgrade() override;

private:
	int healAmount_;
	int energyCost_;
};

#endif
