#ifndef ROBOT_GAME_UTILS_DATA_PATH_HPP_
#define ROBOT_GAME_UTILS_DATA_PATH_HPP_

#include <string>

#ifndef GAME_DATA_DIR
#define GAME_DATA_DIR "."
#endif

inline std::string dataPath(const std::string& relativePath) {
	return std::string(GAME_DATA_DIR) + "/" + relativePath;
}

#endif
