#include <iostream>
// https://blog.csdn.net/fengbingchun/article/details/170290754
// C++23中if consteval的使用

// C++23中引入了consteval if语句，以if consteval开头的语句被称为consteval if语句。consteval
// if语句中的所有子语句均为"控制流受限语句(control-flow-limited
// statements)"。该语句必须是复合语句(compound
// statement，由一对花括号{}包围起来的零条或多条语句组成的语句)。

// 如果语句以if !consteval开头，则复合语句和语句(如果有)必须都是复合语句。此类语句不被视为consteval
// if语句，但等效于consteval if语句。

// C++23引入if consteval，用于在编译期常量求值和运行期求值之间进行分支选择。即在C++23中，可以通过if
// consteval判断当前函数是在编译期(常量求值)还是运行期(求值)执行。

namespace if_consteval_ {
    consteval int f(int i) {
        return i;
    }
    constexpr int g(int i) {
        if consteval {
            return f(i);
        } else {
            return 42;
        }
    }
    constexpr bool is_constant_evaluated() {
        if !consteval {
            return true;
        } else {
            return false;
        }
    }

    constexpr bool is_constant_evaluated2() {
        if consteval {
            return true;
        } else {
            return false;
        }
    }
    void test_if_consteval() {
        constexpr int val{ 88 };
        constexpr int g1 = g(val);
        int g2 = g(val);
        std::cout << "g1: " << g1 << "; g2: " << g2 << std::endl; // g1: 88; g2: 42

        constexpr bool a = is_constant_evaluated();
        bool b = is_constant_evaluated();
        std::cout << std::boolalpha << a << ";" << b << std::endl; // false;true

        constexpr bool a2 = is_constant_evaluated2();
        bool b2 = is_constant_evaluated2();
        std::cout << std::boolalpha << a2 << ";" << b2 << std::endl; // true;false
    }
} // namespace if_consteval_
int main() {
    if_consteval_::test_if_consteval();
}