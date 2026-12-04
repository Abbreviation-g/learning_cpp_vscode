// C++23中头文件print的使用
// https://blog.csdn.net/fengbingchun/article/details/171591691

// C++23新增了标准头文件
// <print>，引入了两个用于格式化输出的函数模板：std::print：格式化输出，不自动添加换行符。std::println：格式化输出，自动在末尾添加换行符。它们基于C++20引入的
// std::format 格式化机制，提供了一种比传统std::cout更简洁、更直观的输出方式。

// std::print：用于按照指定格式输出数据，默认输出到标准输出流stdout，但不会自动添加换行符。

// std::println：相当于在std::print的输出内容末尾自动添加换行符。

// std::print和std::println不刷新(flush)，std::endl = \n + flush。

// std::print和std::println最大的优势是支持C++20的格式化字符串语法。格式化字符串使用{}作为占位符，可以指定参数位置(通过{数字}指定使用哪个参数)、类型、宽度、精度、对齐方式等。

// std::print和std::println继承了std::format的全部格式化能力，常用的格式说明符：

// 1.{:d}：十进制整数；{:05d}：宽度5，不足补0

// 2.{:x}：十六进制小写；{:X}：十六进制大写

// 3.{:b}：二进制

// 4.{:o}：八进制

// 5.{:f}：浮点数；{:.2f}：保留两位小数

// 6.{:e}：科学计数法

// 7.{:>10}：右对齐，宽度10；{:<10}：左对齐，宽度10；{:^10}：居中，宽度10

// std::print和std::println除了默认输出到标准输出stdout，还可以通过FILE*参数指定输出目标。

#include <iostream>
#include <vector>
#include <print>
void test_print() {
    constexpr char name[]{ "Tom" };
    constexpr int age{ 45 };
    constexpr float height{ 175.5F };
    std::print("Name: {}, Age: {}, Height: {}.\n", name, age,
        height); // Name: Tom, Age: 45, Height: 175.5.
    std::print("{2} {1} {0}.\n", 23, "c++", "hello"); // hello c++ 23.
    std::print("{1} {0} {2}.\n", 23, "c++", "hello"); // c++ 23 hello.

    // 不需要输出任何内容,只需要换行
    std::print("\n");
    std::println(); // C++26
    std::println(
        "Name: {}, Age: {}, Height: {}", name, age, height); // Name: Tom, Age: 45, Height: 175.5
    std::println("{2} {1}{0}!", 23, "C++", "Hello"); // Hello C++23!

    // 指定输出格式
    std::println("Default: {}", age); // Default: 45
    std::println("Decimal: {:d}", age); // Decimal: 45
    std::println("Hex: {:#X}", age); // Hex: 0X2D
    std::println("Binary: {:#b}", age); // Binary: 0b101101

    std::println("Fixed: {:.2f}", height); // Fixed: 175.50
    std::println("Scientific: {:e}", height); // Scientific: 1.755000e+02

    std::println("Right: |{:>10}|", name); // Right: |       Tom|
    std::println("Left:  |{:<10}|", name); // Left:  |Tom       |
    std::println("Center:|{:^10}|", name); // Center:|   Tom    |

    std::println("Zero padding: {:05d}", age); // Zero padding: 00045

    bool flag{ true };
    std::println("flag: {}", flag); // 默认情况下,bool类型输出为true或false

    const int *ptr = &age;
    std::println("ptr: {}", static_cast<const void *>(ptr)); // 输出指针

    // FILE
    if (std::FILE *fp = std::fopen("C:\\temp\\from_bookkeeping.py", "w")) {
        std::print(fp, "Name: {}, Age: {}\n", name, age);
        std::println(fp, "height: {:.2f}", height);

        std::fclose(fp);
    } else {
        return;
}

    std::println(stderr, "Error: age: {}", age);
    std::println(stdout, "Success: age: {}", age);
    std::println(std::cout, "age: {}", age); // 也可以直接将格式化输出写入std::cout

    std::vector<int> v{ 1, 2, 3, 4, 5 };
    std::println("vector: {}", v); // 对range的格式化支持

    const std::string addr{ "TianJin" };
    std::println("addr: {}", addr);

    try {
        std::println("name: {:.2f}", 11.2f);
    } catch (const std::format_error &e) {
        std::println("format error: {}",
            e.what()); // name: format error: Invalid presentation type for string
    }
}
int main() {
    test_print();
}