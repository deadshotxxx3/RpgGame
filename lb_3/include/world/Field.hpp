#ifndef ROBOT_GAME_WORLD_FIELD_HPP_
#define ROBOT_GAME_WORLD_FIELD_HPP_

#include "entities/Robot.hpp"
#include "entities/RobotFactory.hpp"
#include "statuses/StatusFactory.hpp"
#include "utils/RandomGenerator.hpp"
#include "world/Cell.hpp"
#include "world/MoveStepResult.hpp"
#include "world/Point.hpp"
#include <map>
#include <vector>

class Field {
public:
	Field(int width, int height);

	int getWidth() const { return width_; }
	int getHeight() const { return height_; }
	bool isWithinBounds(Point position) const;
	bool isPassable(Point position) const;
	int getCellCost(Point position) const;
	bool hasCellStatuses(Point position) const;
	const Cell& getCell(Point position) const;
	void setCell(Point position, const Cell& cell);

	bool canPlaceRobotAt(Point position) const;
	bool canPlaceFactoryAt(Point topLeft) const;
	bool spawnPlayer(Point position, Robot robot);
	bool spawnRobot(Point position, Robot robot);
	bool spawnFactory(Point topLeft, RobotFactory factory);
	Robot takePlayer();

	bool hasRobotAt(Point position) const;
	bool isPlayerDead() const;
	Point getPlayerPosition() const { return playerPosition_; }
	std::vector<Point> getRobotPositions() const;
	Robot& getRobotAt(Point position);
	const Robot& getRobotAt(Point position) const;

	bool isPartOfAnyFactory(Point position) const;
	std::vector<Point> getFactoryPositions() const;
	const RobotFactory& getFactoryAt(Point topLeft) const;
	std::vector<Point> getFactoriesNear(Point center, int radius) const;

	MoveStepResult moveRobotStep(Point from, Point step, int& remainingSpeed);
	bool teleportRobot(Point from, Point to);
	void damageRobot(Point attacker, Point target, int damage);
	void damageFactory(Point attacker, Point factoryCell, int damage);
	void endTurn();

private:
	std::vector<std::vector<Cell>> cells_;
	int width_;
	int height_;

	Point playerPosition_;
	std::map<Point, Robot> robots_;
	std::map<Point, RobotFactory> factories_;

	StatusFactory statusFactory_;
	RandomGenerator random_;

	Point findFactoryContaining(Point position) const;

	void relocateRobot(Point from, Point to);
	void applyCellStatuses(Point position);
	void removeIfDead(Point position, Point killerPosition);
	void removeDeadRobots();
	void spawnEnemyNear(Point factoryTopLeft, RobotFactory& factory);
};

#endif
