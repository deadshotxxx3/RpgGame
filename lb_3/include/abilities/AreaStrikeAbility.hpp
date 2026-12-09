#ifndef ROBOT_GAME_ABILITIES_AREA_STRIKE_ABILITY_HPP_
#define ROBOT_GAME_ABILITIES_AREA_STRIKE_ABILITY_HPP_

#include "abilities/IAbility.hpp"

class AreaStrikeAbility : public IAbility {
public:
	AreaStrikeAbility(int damage, int radius, int energyCost);

	AbilityType getType() const override { return AbilityType::AREA_STRIKE; }
	std::string getDescription() const override;
	std::vector<int> getParameters() const override { return {damage_, radius_, energyCost_}; }
	int getEnergyCost() const override { return energyCost_; }
	bool needsTarget() const override { return false; }

	bool use(Field& field, Point user, Point target) override;
	void upgrade() override;

private:
	int damage_;
	int radius_;
	int energyCost_;
};

#endif
