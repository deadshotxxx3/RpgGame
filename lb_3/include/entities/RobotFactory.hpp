#ifndef ROBOT_GAME_ENTITIES_ROBOT_FACTORY_HPP_
#define ROBOT_GAME_ENTITIES_ROBOT_FACTORY_HPP_

#include "abilities/AbilityFactory.hpp"
#include "entities/Robot.hpp"
#include "entities/RobotStats.hpp"

class RobotFactory {
public:
	RobotFactory(int maxHp, int spawnInterval, const RobotStats& enemyStats, int enemyRank);

	int getHp() const { return currentHp_; }
	int getMaxHp() const { return maxHp_; }
	int getSpawnInterval() const { return spawnInterval_; }
	int getCounter() const { return counter_; }
	int getEnemyRank() const { return enemyRank_; }
	const RobotStats& getEnemyStats() const { return enemyStats_; }
	bool isDestroyed() const { return currentHp_ <= 0; }

	void takeDamage(int damage);
	bool tick();
	Robot createEnemy();
	void restoreState(int hp, int counter);

private:
	int currentHp_;
	int maxHp_;
	int spawnInterval_;
	int counter_;
	RobotStats enemyStats_;
	int enemyRank_;
	AbilityFactory abilityFactory_;
};

#endif
