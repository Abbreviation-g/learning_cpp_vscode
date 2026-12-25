# Sokoban 既可独立构建，也可由 learning_sfml 外层工程作为子项目构建。
cmake_minimum_required(VERSION 3.26)
project(sokoban LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 外层工程已创建 SFML 目标时直接复用，否则在这里获取 SFML 3.0.0。
if(NOT TARGET SFML::Graphics)
    include(FetchContent)
    FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.0
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)
    FetchContent_MakeAvailable(SFML)
endif()

add_executable(sokoban
    src/main.cpp
    src/SokobanGame.cpp)
target_compile_features(sokoban PRIVATE cxx_std_23)
target_link_libraries(sokoban PRIVATE SFML::Graphics)
# 将地图资源目录作为编译定义传入，使程序不依赖启动时的当前工作目录。
target_compile_definitions(sokoban PRIVATE
    SOKOBAN_RESOURCES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resources")
if(MSVC)
    # 源码中包含中文界面文本，明确使用 UTF-8 源码和执行字符集。
    target_compile_options(sokoban PRIVATE /utf-8)
endif()

# 独立生成 Visual Studio 工程时以 Sokoban 为默认启动项目。
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT sokoban)
endif()
