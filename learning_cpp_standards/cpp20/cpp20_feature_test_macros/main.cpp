#include <iostream>
#include <version>
// https://blog.csdn.net/fengbingchun/article/details/139896405
// C++20中的Feature Test Mocros

//      C++20引入了一套以_cpp为前缀的预定义宏。利用这些宏作为工具来评估所需功能的存在。将取决于特定功能的代码段封装在#ifdef和#endif预处理器指令中。定义宏时，相应的代码块将在编译过程中集成；相反，如果宏仍未定义，则编译时会省略该块。
// (1).language features：宏是在每个翻译单元(translation  unit)中预定义的。当工作草案(working
// draft)中包含了相应的feature时，每个宏都扩展为一个与年份和月份相对应的整数字面值。当一个feature发生重大变化时，宏将相应地更新。 (2).library
// features：如果包含头文件<version>或对应的头文件例如<any>，则会定义对应宏。当工作草案(working
// draft)中包含了相应的feature时，每个宏都扩展为一个与年份和月份相对应的整数字面值。当一个feature发生重大变化时，宏将相应地更新。 头文件<version>：
// (1).此头文件是language support library的一部分。此头文件提供有关标准库的实现相关信息(例如特定于实现的库版本宏)。
// (2).定义了很多library feature-test macros，在实现该feature时扩展为一个数字。这个数字表示该feature被添加到C++标准中的年份和月份。
// 支持的宏列表：https://en.cppreference.com/w/cpp/feature_test

int test_feature_test_macros() {
    // language features
#ifdef __cpp_constexpr
    std::cout << "support constexpr" << std::endl;
#else
    std::cout << "Warning: unsupport constexpr" << std::endl;
#endif

#ifdef __cpp_structured_bindings
    std::cout << "support structured bindings" << std::endl;
#else
    std::cout << "Warning: unsupport structured bingdings" << std::endl;
#endif

#ifdef __cpp_consteval
    std::cout << "support consteval" << std::endl;
#else
    std::cout << "Warning: unsupport consteval" << std::endl;
#endif
#ifdef __cpp_aggregate_paren_init
    std::cout << "support aggregate paren init" << std::endl;
#else
    std::cout << "Warning: unsupport aggregate paren init" << std::endl;
#endif

    // library features
#ifdef __cpp_lib_ranges
    std::cout << "ranges library available" << std::endl;
#else
    std::cout << "Warning: ranges library unavailable" << std::endl;
#endif

#ifdef __cpp_lib_filesystem
    std::cout << "filesystem library available" << std::endl;
#else
    std::cout << "Warning: filesystme library unavailable" << std::endl;
#endif

#ifdef __cpp_lib_any
    std::cout << "any library available" << std::endl;
#else
    std::cout << "Warning: any library unavailable" << std::endl;
#endif

#ifdef __cpp_lib_fbc
    std::cout << "fbc library available" << std::endl;
#else
    std::cout << "Warning: fbc library unavailable" << std::endl;
#endif

// support constexpr
// support structured bindings
// support consteval
// support aggregate paren init
// ranges library available
// filesystem library available
// any library available
// Warning: fbc library unavailable
}
int main() {
    test_feature_test_macros();
}