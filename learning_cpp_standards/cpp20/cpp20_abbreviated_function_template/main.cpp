#include <concepts>
#include <iostream>
#include <ostream>
#include <string>
#include <type_traits>
// C++20中的简写函数模板(abbreviated function template)
// 简写函数模板(abbreviated function template):当占位符类型(auto或concept
// auto)出现在函数声明或函数模板声明的参数列表中时，该声明将声明一个函数模板，并且每个占位符的一个虚构模板参数(one invented template
// parameter)将附加到模板参数列表。如下所示：简写函数模板只是指定函数模板的一种简便方法
namespace ns1 {
    template <typename T>
    concept C1 = requires(std::ostream& out, T& obj) {
        { out << obj } -> std::same_as<std::ostream&>;
    };
    template <typename T>
    concept C2 = std::is_integral_v<T>;
    template <typename T>
    concept C3 = std::is_integral_v<T> && std::is_unsigned_v<T>;
    template <typename T>
    concept C4 = std::is_integral_v<T> && std::is_unsigned_v<T> && sizeof(T) < sizeof(int);
    void f1(auto); // same as template<class T> void f1(T)
    void f2(C1 auto); // same as template<C1 T> void f2(T), if C1 is a concept
    void f3(C2 auto...); // same as template<C2... Ts> void f3(Ts...), if C2 is a concept
    void f4(const C3 auto*, C4 auto&); // same as template<C3 T, C4 U> void f4(const T*, U&);

    template <class T, C1 U>
    void g(T x, U y, C1 auto z); // same as template<class T, C1 U, C1 W> void g(T x, U y, W z);

    template <typename T, typename U>
    void f5(const T*, const U&);
    template <>
    void f5<>(const int*, const double&); // specialization of f5<int, const double>
    template <>
    void f5<int>(const int*, const long&);
    template <>
    void f5<int, float>(const int*, const float&);
} // namespace ns1

namespace ns2 {

    auto get_sum(auto a, auto b) { // 不受约束的 auto
        return a + b;
    }

    template <typename T>
    concept C = std::is_integral_v<T> || std::is_floating_point_v<T>;
    auto get_sum2(C auto a, C auto b) {
        return a + b;
    }

    void test_get_sum() {
        std::cout << "sum: " << get_sum(6, 8) << std::endl;
        std::cout << "sum: " << get_sum(6, 8.8) << std::endl;
        std::cout << "sum: " << get_sum(std::string("hello"), std::string(", world")) << std::endl;

        std::cout << "sum2: " << get_sum2(6, 8) << std::endl;
        std::cout << "sum2: " << get_sum2(6, 8.8) << std::endl;
    }

    struct ValueHolder {
        int value;
    };

    // decltype(auto) 按 decltype 规则推导返回类型；未加括号的成员访问表达式得到成员声明类型 int。
    decltype(auto) get_value_without_parentheses(auto& object) {
        return object.value;
    }

    // 加上括号后表达式是左值，因此返回类型变为 int&。
    decltype(auto) get_value_with_parentheses(auto& object) {
        return (object.value);
    }

    void test_decltype_auto_parentheses() {
        ValueHolder object{ 42 };
        // 编译期确认：两种写法分别返回值和引用。
        static_assert(std::is_same_v<decltype(get_value_without_parentheses(object)), int>);
        static_assert(std::is_same_v<decltype(get_value_with_parentheses(object)), int&>);

        decltype(auto) copy = get_value_without_parentheses(object);
        decltype(auto) reference = get_value_with_parentheses(object);
        copy = 10;
        reference = 20; // 修改引用会同时修改 object.value。

        std::cout << "copy: " << copy << ", original: " << object.value << std::endl;
    }
} // namespace ns2

int main() {
    ns2::test_get_sum();
    ns2::test_decltype_auto_parentheses();
}