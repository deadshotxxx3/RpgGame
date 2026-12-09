#ifndef ROBOT_GAME_ENTITIES_ROBOT_HPP_
#define ROBOT_GAME_ENTITIES_ROBOT_HPP_

#include "abilities/AbilityResult.hpp"
#include "abilities/IAbility.hpp"
#include "entities/RobotStats.hpp"
#include "items/Inventory.hpp"
#include "statuses/IStatus.hpp"
#include "world/Point.hpp"
#include <memory>
#include <vector>

class Field;

class Robot {
public:
	explicit Robot(const RobotStats& stats);

	const RobotStats& getStats() const { return stats_; }
	int getDamage() const;
	bool isDead() const { return stats_.hp <= 0; }
	bool canMove() const;

	void changeHp(int change);
	void takeDamage(int damage);
	void restoreEnergy(int amount);
	void interact(Robot& other);
	void addExp(int amount);
	void promoteTo(int rank);
	void endTurn();
	void prepareForNextLevel(bool keepStatuses);
	void restoreStats(const RobotStats& stats);

	void addAbility(std::unique_ptr<IAbility> ability);
	bool hasAbility(AbilityType type) const;
	int getAbilityCount() const { return static_cast<int>(abilities_.size()); }
	const IAbility& getAbility(int index) const { return *abilities_.at(index); }
	void upgradeAbility(int index) { abilities_.at(index)->upgrade(); }
	AbilityResult useAbility(int index, Field& field, Point self, Point target);

	void addStatus(std::unique_ptr<IStatus> status);
	const std::vector<std::unique_ptr<IStatus>>& getStatuses() const { return statuses_; }

	void enableInventory();
	bool hasInventory() const { return inventory_ != nullptr; }
	Inventory& getInventory();
	const Inventory& getInventory() const;

private:
	RobotStats stats_;
	std::vector<std::unique_ptr<IAbility>> abilities_;
	std::vector<std::unique_ptr<IStatus>> statuses_;
	std::unique_ptr<Inventory> inventory_;

	void rankUp();
	bool isOverloaded() const;
	void removeOverload();
	void removeExpiredStatuses();
};

#endif
