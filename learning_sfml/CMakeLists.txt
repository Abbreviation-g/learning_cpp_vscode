# 外层工程提供统一的 CMake 入口，并将俄罗斯方块作为子项目加入。
cmake_minimum_required(VERSION 3.26)
project(learning_sfml LANGUAGES CXX)

# 生成编译数据库，供 IDE 和代码分析工具使用。
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 构建外层工程时一并构建所有游戏子项目。
add_subdirectory(tetris)
add_subdirectory(sokoban)

# 在 Visual Studio 中将 tetris 设为默认启动项目。
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT tetris)
