// C++23中头文件spanstream的使用
// https://blog.csdn.net/fengbingchun/article/details/171592670

// C++23新增了标准头文件<spanstream>，它提供了一组基于 std::span
// 和内存缓冲区的流操作类，允许直接在一段已有的连续内存(数组、std::array、std::vector、字符串字面量、std::string_view等)上进行输入、输出以及格式化读写，而不拥有也不动态扩展该缓冲区。与stringstream相比，spanstream系列不拥有内存、不分配、不拷贝。

// std::spanbuf：std::basic_spanbuf<char>，基于std::span的流缓冲区，固定大小，负责管理读写位置和缓冲区操作。通常不需要直接使用，而是由流类内部包装。

// std::basic_ispanstream：模版类，基于外部内存的只读输入流。

// std::basic_ospanstream：模版类，基于外部内存的只写输出流。

// std::basic_spanstream：模版类， 基于外部内存的同时支持输入和输出流。

// std::ispanstream：std::basic_ispanstream<char>，char类型的输入流别名。用途与std::istringstream类似，它们最大区别：std::istringstream通常从一个std::string内部缓冲区读取，std::ispanstream直接从外部提供的内存范围读取。

// std::ospanstream：std::basic_ospanstream<char>，char类型的输出流别名。用途与std::ostringstream类似，std::ospanstream的缓冲区容量由用户预先指定。

// std::spanstream：std::basic_spanstream<char>，char类型的输入输出流别名。用途与std::stringstream类似。

#include <ios>
#include <iostream>
#include <array>
#include <span>
#include <spanstream>
#include <print>
#include <string>

void test_spanstream() {
    std::array<char, 64> buffer{ '1', '2', '3', ' ', '4', '5', '6', ' ', '7', '8', '9' };
    constexpr char data[] = "name=Tom\nage=45\nscore=98.5\n";

    // std::spanbuf
    std::spanbuf buf{ std::span<char>{ buffer }, std::ios::in | std::ios::out };

    // std::ispanstream
    std::ispanstream stream{ std::span<const char>{ buffer } };
    int a{}, b{}, c{};
    stream >> a >> b >> c;
    std::println("a: {}; b: {}; c: {}", a, b, c); // a: 123; b: 456; c: 789

    std::ispanstream stream2{ std::span<const char>{ data } };
    std::string line{};
    while (std::getline(stream2, line)) {
        std::println("line: {}; length: {}", line, line.size());
    }
    // line: name=Tom; length: 8
    // line: age=45; length: 6
    // line: score=98.5; length: 10
    // line: ; length: 1

    // std::ospanstream
    std::ospanstream stream3{ std::span<char>{ buffer } };
    stream3 << "Temperature: " << 123.45 << " C";
    std::println("buffer: {}", buffer.data()); // buffer: Temperature: 123.45 C

    // std::spanstream
    std::spanstream stream4{ std::span<char>{ buffer } };
    stream4.clear();
    stream4.seekp(0); // seekp(0) 用于移动输出流的“写入位置（put position）”。
    stream4 << 6666 << " " << 8888;
    stream4 >> a >> b;
    std::println("a: {}; b: {}", a, b); // a: 6666; b: 8888
    std::println(
        "buffer: {}", stream4.span()); // buffer: ['6', '6', '6', '6', ' ', '8', '8', '8', '8']
}

int main() {
    test_spanstream();
}