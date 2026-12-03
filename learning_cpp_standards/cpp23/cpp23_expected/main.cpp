#include <expected>
#include <iostream>
#include <string>
// https://blog.csdn.net/fengbingchun/article/details/170805342
// C++23中头文件expected的使用
// C++23中新增加的头文件<expected>主要包含3个模版类：std::expected、std::unexpected、std::bad_expected_access，它们主要解决C++函数错误处理的问题，可以减少异常机制的使用，用于在不抛出异常的情况下返回成功值或错误值。
// std::unexpected：表现为非预期值。通常与std::expected<T, E>配合使用。
//      它本身不是异常类，不会自动抛出异常。
// std::bad_expected_access：该异常表明，在对某个预期对象进行受控访问时，
//      发现其中包含了一个非预期的值(调用std::expected的value()函数时)。它继承自std::exception。
namespace expected_ {
std::expected<int, std::string> divide(int a, int b) {
    if (0 == b) {
        return std::unexpected<std::string>{ "除数不能为0" };
    }
    return a / b;
}
std::expected<int, std::string> get_value(bool success) {
    if (success) {
        return 88;
    }
    return std::unexpected<std::string>{ "操作失败" };
}
void test_excepted() {
    // std::excepted
    auto result1 = divide(10, 3);
    if (result1.has_value()) { // 判断是否成功
        std::cout << "result1: " << result1.value() << std::endl;
        // value()会检查状态，错误状态下抛出std::bad_expected_access<E>
    } else {
        std::cout << "error1: " << result1.error() << std::endl;
    }

    auto result2 = expected_::divide(10, 0);
    if (result2) { // operator bool() 也可以判断是否成功
        std::cout << "result2: " << *result2 << std::endl;
        // operator*()不会进行错误状态检查，错误状态下使用它们属于未定义行为
    } else {
        std::cout << "error2: " << result2.error() << std::endl;
        // error()也要求对象处于错误状态，否则行为未定义
    }

    // std::unexpected
    std::unexpected<std::string> err1{ "文件打开失败" };
    std::cout << err1.error() << std::endl;

    // std::bad_expected_access
    try {
        auto result = get_value(false);
        int val = result.value();
    } catch (const std::bad_expected_access<std::string> &ex) {
        std::cout << "catch bad_expected_access: " << ex.what() << std::endl;
        std::cout << "error: " << ex.error() << std::endl;
    }
    auto result3 = get_value(false);
    std::cout << result3.error() << std::endl;
}
} // namespace expected_
int main() {
    expected_::test_excepted();
}