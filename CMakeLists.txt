cmake_minimum_required(VERSION 3.16)

project(GameProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(game main.cpp ${SOURCES})

target_include_directories(game PRIVATE include)

target_compile_options(game PRIVATE -Wall -Wextra)