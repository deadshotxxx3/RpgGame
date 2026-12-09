#ifndef ROBOT_GAME_ABILITIES_TELEPORT_ABILITY_HPP_
#define ROBOT_GAME_ABILITIES_TELEPORT_ABILITY_HPP_

#include "abilities/IAbility.hpp"

class TeleportAbility : public IAbility {
public:
	TeleportAbility(int range, int energyCost);

	AbilityType getType() const override { return AbilityType::TELEPORT; }
	std::string getDescription() const override;
	std::vector<int> getParameters() const override { return {range_, energyCost_}; }
	int getEnergyCost() const override { return energyCost_; }
	bool needsTarget() const override { return true; }

	bool use(Field& field, Point user, Point target) override;
	void upgrade() override;

private:
	int range_;
	int energyCost_;
};

#endif
