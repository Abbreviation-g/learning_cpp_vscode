cmake_minimum_required(VERSION 3.16)
project(cpp11 VERSION 1.0.0 LANGUAGES CXX)

# https://en.cppreference.com/cpp/11
# ============================================================================
# 独立的 C++11 工程
#
# 本工程只演示 C++11 特性, 编译标准固定为 C++11。
# 每个 <feature>/main.cpp 都是一个独立的可执行 target。
#
# 构建 (在本目录下):
#   cmake --preset mingw
#   cmake --build --preset mingwbuild
# 产物: build/mingw/bin/<target>[.exe]
# ============================================================================

# C++ 标准设置
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 输出目录设置
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 查找线程库(MinGW需要)
find_package(Threads REQUIRED)

# c++11 constexpr
add_executable(cpp11_constexpr cpp11_constexpr/main.cpp)

# c++11 自定义字面量
add_executable(cpp11_custom_literal cpp11_custom_literal/main.cpp)

# c++11 指针空值类型 - nullptr
add_executable(cpp11_nullptr cpp11_nullptr/main.cpp)

# c++11 原始字面量
add_executable(cpp11_r_string cpp11_r_string/main.cpp)

# c++11 auto decltype 自动类型推导
add_executable(cpp11_auto_decltype cpp11_auto_decltype/main.cpp)

# c++11 final和override
add_executable(cpp11_final_override cpp11_final_override/main.cpp)

# c++11 模板的优化
add_executable(cpp11_template cpp11_template/main.cpp)

# c++11 using的使用
add_executable(cpp11_using cpp11_using/main.cpp)

# c++11 委托构造和继承构造函数
add_executable(cpp11_constructor cpp11_constructor/main.cpp)

# c++11 列表初始化
add_executable(cpp11_list_init cpp11_list_init/main.cpp)

# c++11 基于范围的for循环
add_executable(cpp11_for_range cpp11_for_range/main.cpp)

# c++11 可调用对象包装器、绑定器
add_executable(cpp11_bind cpp11_bind/main.cpp)

# c++11 Lambda表达式
add_executable(cpp11_lambda cpp11_lambda/main.cpp)

# c++11 右值引用
add_executable(cpp11_rvalue_reference cpp11_rvalue_reference/main.cpp)

# c++11 转移和完美转发
add_executable(cpp11_move_forward cpp11_move_forward/main.cpp)

# c++11 共享智能指针
add_executable(cpp11_shared_ptr cpp11_shared_ptr/main.cpp)

# c++11 独占的智能指针
add_executable(cpp11_unique_ptr cpp11_unique_ptr/main.cpp)

# c++11 弱引用智能指针
add_executable(cpp11_weak_ptr cpp11_weak_ptr/main.cpp)

# c++11 强类型枚举
add_executable(cpp11_enum cpp11_enum/main.cpp)

# c++11 扩展的 friend 语法
add_executable(cpp11_friend cpp11_friend/main.cpp)

# c++11 类成员的快速初始化
add_executable(cpp11_quick_init cpp11_quick_init/main.cpp)

# c++11 非受限联合体
add_executable(cpp11_union cpp11_union/main.cpp)

# c++11 long long 整形
add_executable(cpp11_longlong cpp11_longlong/main.cpp)

# c++11 noexcept
add_executable(cpp11_noexcept cpp11_noexcept/main.cpp)

# c++11 静态断言 static_assert
add_executable(cpp11_static_assert cpp11_static_assert/main.cpp)

# c++11 默认函数控制 =default 与 =delete
add_executable(cpp11_default_delete cpp11_default_delete/main.cpp)

# c++11 POD类型
add_executable(cpp11_pod cpp11_pod/main.cpp)

# c++11 call_once
add_executable(cpp11_call_once cpp11_call_once/main.cpp)

# c++11 多线程异步操作
add_executable(cpp11_async cpp11_async/main.cpp)

# c++11 原子变量
add_executable(cpp11_atomic cpp11_atomic/main.cpp)

# c++11 C++线程同步之条件变量
add_executable(cpp11_condition cpp11_condition/main.cpp)

# c++11 C++线程同步之互斥锁
add_executable(cpp11_mutex cpp11_mutex/main.cpp)

# c++11 命名空间 - this_thread
add_executable(cpp11_this_thread cpp11_this_thread/main.cpp)

# c++11 C++线程的使用
add_executable(cpp11_thread cpp11_thread/main.cpp)

# c++11 数值类型和字符串之间的转换
add_executable(cpp11_convert cpp11_convert/main.cpp)

# c++11 处理日期和时间的chrono库
add_executable(cpp11_chrono cpp11_chrono/main.cpp)

# C++11 引用限定符
add_executable(cpp11_reference_qualifiers cpp11_reference_qualifiers/main.cpp)

# C++11 线程局部存储（TLS）
add_executable(cpp11_thread_local cpp11_thread_local/main.cpp)