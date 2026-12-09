#include "view/ConsoleRenderer.hpp"
#include <iostream>

namespace {
	const std::string kReset = "\033[0m";
	const std::string kCursorColor = "\033[43m\033[30m";
	const std::string kSeparator = "|   ";
	constexpr int kCellWidth = 2;
	constexpr int kMediumCellCost = 2;
	constexpr int kNearbyRadius = 4;

	const std::string kModeNames[] = {
		"стандартный",
		"подсветка врагов",
		"подсветка непроходимых клеток",
		"подсветка клеток со статусами"
	};
}

void ConsoleRenderer::drawGame(const StyleTable& style, const Field& field,
		const VisibilityMap& visibility, const GameScreen& screen,
		const std::string& controlsHelp) const {
	clearScreen();
	std::vector<std::string> panel = buildSidePanel(field, visibility, screen);
	int panelSize = static_cast<int>(panel.size());

	for (int y = 0; y < field.getHeight(); ++y) {
		for (int x = 0; x < field.getWidth(); ++x) {
			std::cout << drawCell(style, field, visibility, screen, Point{x, y});
		}
		std::cout << kSeparator;
		if (y < panelSize) {
			std::cout << panel[y];
		}
		std::cout << "\n";
	}

	std::string indent(field.getWidth() * kCellWidth, ' ');
	for (int i = field.getHeight(); i < panelSize; ++i) {
		std::cout << indent << kSeparator << panel[i] << "\n";
	}

	if (!screen.message.empty()) {
		std::cout << "\n" << screen.message << "\n";
	}
	if (!screen.menu.isEmpty()) {
		std::cout << "\n";
		printMenuOptions(screen.menu);
	}
	std::cout << "\n" << controlsHelp << "\n" << std::flush;
}

void ConsoleRenderer::drawMenu(const Menu& menu, const std::string& message,
		const std::string& controlsHelp) const {
	clearScreen();
	std::cout << "=== РОБОТЫ ===\n\n";
	printMenuOptions(menu);
	if (!message.empty()) {
		std::cout << "\n" << message << "\n";
	}
	std::cout << "\n" << controlsHelp << "\n" << std::flush;
}

void ConsoleRenderer::clearScreen() const {
	std::cout << "\033[2J\033[H";
}

void ConsoleRenderer::printMenuOptions(const Menu& menu) const {
	std::cout << menu.getTitle() << "\n";
	const std::vector<std::string>& options = menu.getOptions();
	for (int i = 0; i < static_cast<int>(options.size()); ++i) {
		std::string marker = "   ";
		if (i == menu.getSelected()) {
			marker = " > ";
		}
		std::cout << marker << options[i] << "\n";
	}
}

std::string ConsoleRenderer::drawCell(const StyleTable& style, const Field& field,
		const VisibilityMap& visibility, const GameScreen& screen, Point position) const {
	DrawObject object = chooseObject(field, visibility, screen.mode, position);
	const Appearance& appearance = style.get(screen.mode, object);
	std::string text = std::string(1, appearance.symbol) + " ";

	if (position == screen.cursor) {
		return kCursorColor + text + kReset;
	}
	if (appearance.color.empty()) {
		return text;
	}
	return appearance.color + text + kReset;
}

DrawObject ConsoleRenderer::chooseObject(const Field& field, const VisibilityMap& visibility,
		VisualizationMode mode, Point position) const {
	if (!visibility.isCurrentlyVisible(position)) {
		if (visibility.isKnownImpassable(position)) {
			return DrawObject::KNOWN_WALL;
		}
		return DrawObject::UNKNOWN;
	}
	if (field.isPartOfAnyFactory(position)) {
		return DrawObject::FACTORY;
	}
	if (field.hasRobotAt(position)) {
		if (position == field.getPlayerPosition()) {
			return DrawObject::PLAYER;
		}
		if (field.getRobotAt(position).getStats().team == TypeRobot::FRIENDLY) {
			return DrawObject::ALLY;
		}
		return DrawObject::ENEMY;
	}
	return chooseGroundObject(field, mode, position);
}

DrawObject ConsoleRenderer::chooseGroundObject(const Field& field, VisualizationMode mode,
		Point position) const {
	if (!field.isPassable(position)) {
		return DrawObject::WALL;
	}
	if (mode == VisualizationMode::HIGHLIGHT_STATUS_CELLS && field.hasCellStatuses(position)) {
		return DrawObject::STATUS_CELL;
	}

	int cost = field.getCellCost(position);
	if (cost == kMediumCellCost) {
		return DrawObject::MEDIUM_FLOOR;
	}
	if (cost > kMediumCellCost) {
		return DrawObject::HARD_FLOOR;
	}
	return DrawObject::FLOOR;
}

std::vector<std::string> ConsoleRenderer::buildSidePanel(const Field& field,
		const VisibilityMap& visibility, const GameScreen& screen) const {
	std::vector<std::string> lines;
	lines.push_back("Уровень " + std::to_string(screen.levelNumber) + " " + screen.levelsText);
	lines.push_back("Сложность: " + screen.difficultyName);
	for (const std::string& name : screen.modifierNames) {
		lines.push_back("  * " + name);
	}
	lines.push_back("Режим: " + kModeNames[static_cast<int>(screen.mode)]);
	lines.push_back("Осталось скорости: " + std::to_string(screen.remainingSpeed));

	std::vector<std::string> playerLines =
		buildPlayerLines(field.getRobotAt(field.getPlayerPosition()));
	lines.insert(lines.end(), playerLines.begin(), playerLines.end());
	std::vector<std::string> nearbyLines = buildNearbyLines(field, visibility);
	lines.insert(lines.end(), nearbyLines.begin(), nearbyLines.end());
	return lines;
}

std::vector<std::string> ConsoleRenderer::buildPlayerLines(const Robot& player) const {
	const RobotStats& stats = player.getStats();
	std::vector<std::string> lines;
	lines.push_back("Здоровье: " + std::to_string(stats.hp) + "/" +
		std::to_string(stats.maxHp) + "   Ранг: " + std::to_string(stats.rank));
	lines.push_back("Урон: " + std::to_string(player.getDamage()) +
		"   Скорость: " + std::to_string(stats.speed) +
		"   Обзор: " + std::to_string(stats.visionRadius));
	lines.push_back("Энергия: " + std::to_string(stats.energy) + "/" +
		std::to_string(stats.maxEnergy) + "   Опыт: " + std::to_string(stats.currentExp) +
		"/" + std::to_string(stats.needExp));
	lines.push_back("Статусы: " + formatStatuses(player));

	lines.push_back("Способности:");
	for (int i = 0; i < player.getAbilityCount(); ++i) {
		lines.push_back("  " + std::to_string(i + 1) + ". " +
			player.getAbility(i).getDescription());
	}

	const Inventory& inventory = player.getInventory();
	lines.push_back("Инвентарь:");
	for (int i = 0; i < inventory.getItemCount(); ++i) {
		lines.push_back("  " + std::to_string(i + 1) + ". " + inventory.getItem(i).getName());
	}
	return lines;
}

std::vector<std::string> ConsoleRenderer::buildNearbyLines(const Field& field,
		const VisibilityMap& visibility) const {
	Point playerPosition = field.getPlayerPosition();
	std::vector<std::string> enemyLines;
	std::vector<std::string> allyLines;
	for (const Point& position : field.getRobotPositions()) {
		bool isVisible = visibility.isCurrentlyVisible(position);
		if (position != playerPosition && isVisible) {
			const Robot& robot = field.getRobotAt(position);
			if (robot.getStats().team == TypeRobot::FRIENDLY) {
				allyLines.push_back(formatRobotLine(position, robot));
			}
			else if (playerPosition.distanceTo(position) <= kNearbyRadius) {
				enemyLines.push_back(formatRobotLine(position, robot));
			}
		}
	}

	std::vector<std::string> factoryLines;
	for (const Point& topLeft : field.getFactoryPositions()) {
		bool isNear = playerPosition.distanceTo(topLeft) <= kNearbyRadius;
		if (isNear && visibility.isCurrentlyVisible(topLeft)) {
			const RobotFactory& factory = field.getFactoryAt(topLeft);
			factoryLines.push_back("  " + topLeft.toString() + " ОЗ " +
				std::to_string(factory.getHp()) + "/" + std::to_string(factory.getMaxHp()));
		}
	}

	std::vector<std::string> lines;
	lines.push_back("Враги рядом:");
	lines.insert(lines.end(), enemyLines.begin(), enemyLines.end());
	lines.push_back("Союзники:");
	lines.insert(lines.end(), allyLines.begin(), allyLines.end());
	lines.push_back("Заводы рядом:");
	lines.insert(lines.end(), factoryLines.begin(), factoryLines.end());
	return lines;
}

std::string ConsoleRenderer::formatRobotLine(Point position, const Robot& robot) const {
	const RobotStats& stats = robot.getStats();
	return "  " + position.toString() + " ОЗ " + std::to_string(stats.hp) + "/" +
		std::to_string(stats.maxHp) + " ранг " + std::to_string(stats.rank) + " " +
		formatStatuses(robot);
}

std::string ConsoleRenderer::formatStatuses(const Robot& robot) const {
	if (robot.getStatuses().empty()) {
		return "нет";
	}

	std::string result;
	for (const auto& status : robot.getStatuses()) {
		if (!result.empty()) {
			result += ", ";
		}
		result += status->getName() + "(" + std::to_string(status->getValue()) + ")";
	}
	return result;
}
