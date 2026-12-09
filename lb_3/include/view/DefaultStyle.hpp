#ifndef ROBOT_GAME_VIEW_DEFAULT_STYLE_HPP_
#define ROBOT_GAME_VIEW_DEFAULT_STYLE_HPP_

#include "view/StyleTable.hpp"
#include <string>

class DefaultStyle {
public:
	DefaultStyle();

	const StyleTable& getTable() const { return table_; }
	std::string getWarning() const { return ""; }

private:
	StyleTable table_;
};

#endif
