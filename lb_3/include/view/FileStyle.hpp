#ifndef ROBOT_GAME_VIEW_FILE_STYLE_HPP_
#define ROBOT_GAME_VIEW_FILE_STYLE_HPP_

#include "view/StyleTable.hpp"
#include <string>

class FileStyle {
public:
	FileStyle();

	const StyleTable& getTable() const { return table_; }
	std::string getWarning() const { return warning_; }

private:
	StyleTable table_;
	std::string warning_;

	StyleTable readTable(const std::string& path) const;
	void applyLine(StyleTable& table, const std::string& line) const;
};

#endif
