// C++20中的基于范围的for循环(range-based for loop)
// https://blog.csdn.net/fengbingchun/article/details/140225550
#include <cstddef>
#include <iostream>
#include <map>
#include <vector>
#include <array>

void for_loop_cpp11() {
    const std::vector<int> vec{ 1, 2, 3, 4, 5 };
    for (const auto& item : vec) {
        std::cout << item << ", ";
    }
    std::cout << "\n";
}
void structured_bingding_cpp17() {
    std::map<int, int> m{ { 1, -1 }, { 2, -2 }, { 3, -3 } };
    for (const auto& [key, value] : m) {
        std::cout << key << "," << value << "; ";
    }
    std::cout << "\n";
}
void for_cpp20() {
    constexpr std::array<int, 5> vec2{ 1, 2, 3, 4, 5 };
    std::array<int,5> vec{ 1, 2, 3, 4, 5 };
    for (auto n = vec.size(), m = static_cast<size_t>(0); const auto& i : vec) {
        std::cout << --n + i << "," << ++m << "; ";
    }
    std::cout << std::endl;
    for (const auto vec = std::vector{ -1, -2, -3, -4, -5 }; const auto& i : vec) {
        std::cout << i << ", ";
    }
    std::cout << std::endl;
}

int main() {
    std::cout << "---------------------" << "\n";
    for_loop_cpp11();
    std::cout << "---------------------" << "\n";
    structured_bingding_cpp17();
    std::cout << "---------------------" << "\n";
    for_cpp20();
}
