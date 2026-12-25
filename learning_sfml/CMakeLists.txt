# 指定项目所需的最低 CMake 版本，并声明这是一个 C++ 项目。
cmake_minimum_required(VERSION 3.26)
project(learning_sfml LANGUAGES CXX)

# C++ 标准设置
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 输出目录设置
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 生成编译数据库，便于 IDE 和代码分析工具读取编译参数。
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# 将可执行程序统一输出到当前构建目录下的 bin 文件夹。
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 通过 FetchContent 在配置阶段获取 SFML 源码。
include(FetchContent)
# 固定使用 SFML 3.0.0，避免依赖版本变化影响构建结果。
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

# 将程序入口和俄罗斯方块逻辑源码编译为 main 可执行目标。
add_executable(main
    src/main.cpp
    src/TetrisGame.cpp)
# 本项目使用 C++17，并链接 SFML 图形模块。
target_compile_features(main PRIVATE cxx_std_23)
target_link_libraries(main PRIVATE SFML::Graphics)

# 在 Visual Studio 中将 main 设置为默认启动项目。
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT main)
