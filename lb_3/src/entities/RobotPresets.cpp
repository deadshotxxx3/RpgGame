#include "entities/RobotPresets.hpp"

namespace {
	constexpr int kPlayerMaxHp = 20;
	constexpr int kPlayerDamage = 5;
	constexpr int kPlayerHeal = 4;
	constexpr int kPlayerMaxEnergy = 10;
	constexpr int kPlayerNeedExp = 20;
	constexpr int kPlayerSpeed = 3;
	constexpr int kPlayerVisionRadius = 5;

	constexpr int kEnemyMaxHp = 10;
	constexpr int kEnemyDamage = 3;
	constexpr int kEnemyHeal = 2;
	constexpr int kEnemyMaxEnergy = 8;
	constexpr int kEnemyNeedExp = 15;
	constexpr int kEnemySpeed = 3;
	constexpr int kEnemyVisionRadius = 4;

	constexpr int kAllyMaxHp = 15;
	constexpr int kAllyDamage = 2;
	constexpr int kAllyHeal = 3;
	constexpr int kAllyMaxEnergy = 10;
	constexpr int kAllyNeedExp = 20;
	constexpr int kAllySpeed = 3;
	constexpr int kAllyVisionRadius = 3;

	constexpr int kFactoryMaxHp = 20;
	constexpr int kFactoryEnemyMaxHp = 8;
	constexpr int kFactoryEnemyDamage = 2;
	constexpr int kFactoryEnemyHeal = 1;
	constexpr int kFactoryEnemyMaxEnergy = 6;
	constexpr int kFactoryEnemyNeedExp = 10;
	constexpr int kFactoryEnemySpeed = 3;
	constexpr int kFactoryEnemyVisionRadius = 3;
}

Robot RobotPresets::createPlayer() const {
	RobotStats stats{TypeRobot::FRIENDLY, kPlayerMaxHp, kPlayerDamage, kPlayerHeal,
		kPlayerMaxEnergy, kPlayerNeedExp, kPlayerSpeed, kPlayerVisionRadius};
	Robot player(stats);
	player.enableInventory();
	return player;
}

Robot RobotPresets::createEnemy(int rank) {
	RobotStats stats{TypeRobot::HOSTILE, kEnemyMaxHp, kEnemyDamage, kEnemyHeal,
		kEnemyMaxEnergy, kEnemyNeedExp, kEnemySpeed, kEnemyVisionRadius};
	Robot enemy(stats);
	enemy.addAbility(abilityFactory_.createEnemyAbility());
	enemy.promoteTo(rank);
	return enemy;
}

Robot RobotPresets::createAlly() const {
	RobotStats stats{TypeRobot::FRIENDLY, kAllyMaxHp, kAllyDamage, kAllyHeal,
		kAllyMaxEnergy, kAllyNeedExp, kAllySpeed, kAllyVisionRadius};
	return Robot(stats);
}

RobotFactory RobotPresets::createFactory(int enemyRank, int spawnInterval) const {
	RobotStats enemyStats{TypeRobot::HOSTILE, kFactoryEnemyMaxHp, kFactoryEnemyDamage,
		kFactoryEnemyHeal, kFactoryEnemyMaxEnergy, kFactoryEnemyNeedExp, kFactoryEnemySpeed,
		kFactoryEnemyVisionRadius};
	return RobotFactory(kFactoryMaxHp, spawnInterval, enemyStats, enemyRank);
}
