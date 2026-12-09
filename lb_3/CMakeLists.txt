cmake_minimum_required(VERSION 3.16)
project(RobotGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(game main.cpp ${SOURCES})
target_include_directories(game PRIVATE include)
target_compile_options(game PRIVATE -Wall -Wextra)
target_compile_definitions(game PRIVATE GAME_DATA_DIR="${CMAKE_SOURCE_DIR}")
