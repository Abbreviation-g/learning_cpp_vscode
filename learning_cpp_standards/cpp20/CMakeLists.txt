cmake_minimum_required(VERSION 3.16)
project(cpp20 VERSION 1.0.0 LANGUAGES CXX)

# https://en.cppreference.com/cpp/20
# ============================================================================
# 独立的 C++20 工程
#
# 本工程只演示 C++20 特性, 编译标准固定为 C++20。
# 每个 <feature>/main.cpp 都是一个独立的可执行 target。
#
# 构建 (在本目录下):
#   cmake --preset mingw
#   cmake --build --preset mingwbuild
# 产物: build/mingw/bin/<target>[.exe]
# ============================================================================

# C++ 标准设置
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 输出目录设置
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 查找线程库(MinGW需要)
find_package(Threads REQUIRED)

# C++20中线程类std::jthread的使用
add_executable(cpp20_jthread cpp20_jthread/main.cpp)
target_link_libraries(cpp20_jthread Threads::Threads)

# C++20 concepts / ranges
add_executable(cpp20_ranges cpp20_ranges/main.cpp)

# C++20中头文件source_location的使用
add_executable(cpp20_source_location cpp20_source_location/main.cpp)

# C++20中头文件span的使用
add_executable(cpp20_span cpp20_span/main.cpp)

# C++20中头文件syncstream的使用
add_executable(cpp20_syncstream cpp20_syncstream/main.cpp)
target_link_libraries(cpp20_syncstream Threads::Threads)

# C++20中头文件numbers的使用
add_executable(cpp20_numbers cpp20_numbers/main.cpp)

# C++20中头文件format的使用
add_executable(cpp20_format cpp20_format/main.cpp)

# C++20中头文件concepts的使用
add_executable(cpp20_concepts cpp20_concepts/main.cpp)

# C++20中头文件compare的使用
add_executable(cpp20_compare cpp20_compare/main.cpp)

# cpp20_feature_test_macros
add_executable(cpp20_feature_test_macros cpp20_feature_test_macros/main.cpp)

# C++20中的三向比较运算符(three-way comparison operator)
add_executable(cpp20_comparison_three_way cpp20_comparison_three_way/main.cpp)

# C++20中的指定初始化器(designated initializers)
add_executable(cpp20_designated_initializers cpp20_designated_initializers/main.cpp)

# C++20中的基于范围的for循环(range-based for loop)
add_executable(cpp20_range_based_for_loop cpp20_range_based_for_loop/main.cpp)

# C++20中的consteval说明符
add_executable(cpp20_consteval cpp20_consteval/main.cpp)

# c++20 静态初始化 constinit
add_executable(cpp20_constinit cpp20_constinit/main.cpp)

# C++20 协程机制（Coroutines）
add_executable(cpp20_coroutines 
cpp20_coroutines/main.cpp 
cpp20_coroutines/fibonaccci.cpp 
cpp20_coroutines/fibonacci_coroutinue.cpp 
cpp20_coroutines/event_loop.cpp)

# C++20中的约束与概念
add_executable(cpp20_constraint cpp20_constraint/main.cpp cpp20_constraint/my_concept.cpp cpp20_constraint/my_concept2.cpp)

# C++20中的简写函数模板(abbreviated function template)
add_executable(cpp20_abbreviated_function_template cpp20_abbreviated_function_template/main.cpp)

# C++20中lambda表达式新增加支持的features
add_executable(cpp20_lambda cpp20_lambda/main.cpp)

# C++20中支持的非类型模板参数
add_executable(cpp20_template_variable cpp20_template_variable/main.cpp)

# C++20中头文件bit的使用
add_executable(cpp20_bit cpp20_bit/main.cpp)