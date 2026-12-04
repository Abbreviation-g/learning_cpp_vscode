// https://blog.csdn.net/fengbingchun/article/details/171159768
// C++23中模版类std::generator的使用
// C++23在标准库
// 中新增了头文件<generator>，并引入了模板类std::generator。std::generator的主要作用是：以协程(coroutine)的方式实现惰性序列生成(lazy
// sequence
// generation)，让函数能够逐个产生数据，而不必一次性生成并返回整个容器。std::generator是标准库提供的同步协程生成器。std::generator是C++20中对引入协程机制的高层封装。

// C++20引入了三个协程关键字
// ：co_await：等待一个异步操作完成；co_yield：产生一个值，并暂停协程；co_return：结束协程。参考：https://blog.csdn.net/fengbingchun/article/details/140748703

// 适合std::generator的场景：惰性无限序列(如斐波那契、随机数等，按需生成，不占内存
// )、流式处理大文件、状态机(解析JSON/XML)、与ranges管道配合等。

// std::generator是同步生成器，非异步，不能在std::generator协程里使用co_await。

// std::generator不可拷贝，只能移动。
#include <cstdint>
#include <fstream>
#include <iostream>
#include <generator>
#include <string>

// 在 .vscode/settings.json 启用 MinGW 的 --query-driver，让 clangd 获取 GCC 标准库路径。
// 在 .clangd 移除不适用于 GCC 的 --target 参数，并添加 -fsized-deallocation。
namespace generator_ {

// std::generator采用惰性生成方式
std::generator<int> generate_numbers(int start) {
    for (int i = start; i <= 5 + start; ++i) {
        std::cout << static_cast<char>('A' + i - start) << " ";
        co_yield i; // 逐个生成
    }

    co_return; // 表示协程正常结束,可省略
}

std::generator<std::uint64_t> fibonacci() {
    std::uint64_t a{ 0 };
    std::uint64_t b{ 1 };
    while (true) { // 注意:此处为无限循环
        co_yield a;

        const auto next = a + b;
        a = b;
        b = next;
    }
}
std::generator<std::string> read_lines(const char *path) {
    std::ifstream in{ path };
    if (!in.is_open()) {
        std::cout << "file name: " << path << std::endl;
        co_yield "failed to open file";
    }

    std::string line;
    while (std::getline(in, line)) {
        co_yield line;
    }
}

void test_generator() {
    for (auto value : generator_::generate_numbers(10))
        std::cout << value << ' ';
    std::cout << std::endl;
    // A 10 B 11 C 12 D 13 E 14 F 15

    int count = 0;
    for (auto value : generator_::fibonacci()) {
        std::cout << value << ' ';
        if (++count >= 15)
            break;
    }
    std::cout << std::endl;
    // 0 1 1 2 3 5 8 13 21 34 55 89 144 233 377

    // generator_::fibonacci()：按需生成斐波那契数，序列本身是无限的。
// |：C++ ranges 的管道运算符，把左边的范围交给右边的视图处理。
// std::views::take(15)：创建一个只包含前 15 个元素的视图。
// for 循环：逐个取出并输出这些值，不需要把整串数字先存进容器。
    for (auto value : generator_::fibonacci() | std::views::take(15)) // 与range视图组合
        std::cout << value << ' ';
    std::cout << std::endl;
    // 0 1 1 2 3 5 8 13 21 34 55 89 144 233 377

        int i{ 0 };

    for(auto line: read_lines("C:\\temp\\temp19.txt")) {
        std::cout << line << std::endl;
        if(++i > 4) {
            break;
        }
    }
}
} // namespace generator_

int main() {
    generator_::test_generator();
}