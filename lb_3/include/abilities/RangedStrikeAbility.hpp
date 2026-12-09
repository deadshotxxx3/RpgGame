#ifndef ROBOT_GAME_ABILITIES_RANGED_STRIKE_ABILITY_HPP_
#define ROBOT_GAME_ABILITIES_RANGED_STRIKE_ABILITY_HPP_

#include "abilities/IAbility.hpp"

class RangedStrikeAbility : public IAbility {
public:
	RangedStrikeAbility(int damage, int range, int energyCost, int burningTurns);

	AbilityType getType() const override { return AbilityType::RANGED_STRIKE; }
	std::string getDescription() const override;
	std::vector<int> getParameters() const override {
		return {damage_, range_, energyCost_, burningTurns_};
	}
	int getEnergyCost() const override { return energyCost_; }
	bool needsTarget() const override { return true; }

	bool use(Field& field, Point user, Point target) override;
	void upgrade() override;

private:
	int damage_;
	int range_;
	int energyCost_;
	int burningTurns_;
};

#endif
