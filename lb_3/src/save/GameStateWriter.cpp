#include "save/GameStateWriter.hpp"
#include "world/StatusLetters.hpp"
#include <sstream>

namespace {
	const std::string kHeader = "robot_game_save";
	constexpr int kSaveVersion = 1;
	constexpr int kNoInventory = -1;
}

std::string GameStateWriter::write(const GameState& state) const {
	std::ostringstream out;
	out << kHeader << " " << kSaveVersion << "\n";
	out << "mode " << state.modeName << "\n";
	out << "level " << state.levelNumber << "\n";
	out << "difficulty " << static_cast<int>(state.difficulty.getLevel()) << "\n";

	const std::vector<Modifier>& modifiers = state.difficulty.getModifiers();
	out << "modifiers " << modifiers.size();
	for (Modifier modifier : modifiers) {
		out << " " << static_cast<int>(modifier);
	}
	out << "\n";

	out << "turn " << state.remainingSpeed << " " << (state.abilityUsedThisTurn ? 1 : 0) << "\n";
	out << "field " << state.field.getWidth() << " " << state.field.getHeight() << "\n";
	writeCells(out, state.field);
	writeFactories(out, state.field);
	writeRobots(out, state.field);
	out << "end\n";
	return out.str();
}

void GameStateWriter::writeCells(std::ostream& out, const Field& field) const {
	out << "cells\n";
	for (int y = 0; y < field.getHeight(); ++y) {
		for (int x = 0; x < field.getWidth(); ++x) {
			const Cell& cell = field.getCell(Point{x, y});
			if (x > 0) {
				out << " ";
			}
			if (!cell.isPassable()) {
				out << "#";
			}
			else {
				out << cell.getCost();
				for (StatusType status : cell.getStatuses()) {
					out << statusToLetter(status);
				}
			}
		}
		out << "\n";
	}
}

void GameStateWriter::writeFactories(std::ostream& out, const Field& field) const {
	std::vector<Point> positions = field.getFactoryPositions();
	out << "factories " << positions.size() << "\n";
	for (const Point& topLeft : positions) {
		const RobotFactory& factory = field.getFactoryAt(topLeft);
		out << "factory " << topLeft.x << " " << topLeft.y << " " << factory.getHp() << " "
			<< factory.getMaxHp() << " " << factory.getSpawnInterval() << " "
			<< factory.getCounter() << " " << factory.getEnemyRank() << "\n";
		out << "stats ";
		writeBaseStats(out, factory.getEnemyStats());
		out << "\n";
	}
}

void GameStateWriter::writeRobots(std::ostream& out, const Field& field) const {
	std::vector<Point> positions = field.getRobotPositions();
	out << "robots " << positions.size() << "\n";
	for (const Point& position : positions) {
		if (position == field.getPlayerPosition()) {
			out << "player ";
		}
		else {
			out << "robot ";
		}
		out << position.x << " " << position.y << "\n";
		writeRobot(out, field.getRobotAt(position));
	}
}

void GameStateWriter::writeRobot(std::ostream& out, const Robot& robot) const {
	const RobotStats& stats = robot.getStats();
	out << "stats ";
	writeBaseStats(out, stats);
	out << " " << stats.hp << " " << stats.energy << " " << stats.currentExp << " " << stats.rank
		<< "\n";

	out << "abilities " << robot.getAbilityCount() << "\n";
	for (int i = 0; i < robot.getAbilityCount(); ++i) {
		const IAbility& ability = robot.getAbility(i);
		writeParameters(out, static_cast<int>(ability.getType()), ability.getParameters());
	}

	out << "statuses " << robot.getStatuses().size() << "\n";
	for (const auto& status : robot.getStatuses()) {
		writeParameters(out, static_cast<int>(status->getType()), status->getParameters());
	}

	if (!robot.hasInventory()) {
		out << "inventory " << kNoInventory << "\n";
		return;
	}
	const Inventory& inventory = robot.getInventory();
	out << "inventory " << inventory.getItemCount() << "\n";
	for (int i = 0; i < inventory.getItemCount(); ++i) {
		const IItem& item = inventory.getItem(i);
		writeParameters(out, static_cast<int>(item.getType()), item.getParameters());
	}
}

void GameStateWriter::writeBaseStats(std::ostream& out, const RobotStats& stats) const {
	out << static_cast<int>(stats.team) << " " << stats.maxHp << " " << stats.damage << " "
		<< stats.heal << " " << stats.maxEnergy << " " << stats.needExp << " " << stats.speed
		<< " " << stats.visionRadius;
}

void GameStateWriter::writeParameters(std::ostream& out, int type,
		const std::vector<int>& parameters) const {
	out << type << " " << parameters.size();
	for (int value : parameters) {
		out << " " << value;
	}
	out << "\n";
}
