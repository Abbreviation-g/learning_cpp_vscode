#include <cstddef>
#include <iostream>
#include <mdspan>
#include <vector>
// https://blog.csdn.net/fengbingchun/article/details/171159875
// C++23中头文件mdspan的使用

// C++23在标准库中新增了头文件<mdspan>，并引入了模版类std::mdspan及其相关类型，用于以统一、灵活、高效的方式访问多维数组，是一种非拥有的多维数组视图(multi-dimensional
// span)的标准库实现，类似 std::span 从1D扩展到N-D。

// std::mdspan：是一个多维数组视图，提供多维数组
// 的访问接口。它本身不负责分配、释放或者拥有数据内存，而是通过一个数据句柄和多维索引，将一维连续或非连续内存映射成多维数组。

// std::extents：用于描述多维数组的维度数量以及每个维度的大小。有两种常见使用方式，静态维度(数组的维度大小在编译期就能确定)和动态维度(数组的维度大小在运行时才确定)。

// std::dextents：别名模版，用于简化全部维度都是动态维度的情况。

// std::layout_right：定义行优先的内存布局。是std::mdspan默认采用的内存布局。

// std::layout_left：定义列优先的内存布局。

// std::layout_stride：定义自定义步长的内存布局。

// std::default_accessor：定义如何通过数据句柄访问具体元素。

void test_mdspan() {
    constexpr size_t rows{ 3 };
    constexpr size_t cols{ 4 };
    std::vector<int> data{ rows * cols };

    // 创建二维数组视图, matrix并没有创建新的二维数组,而是将data中的一维数据映射成二维视图
    std::mdspan<int, std::dextents<size_t, 2>> matrix{ data.data(), rows, cols };
    // 等价于: std::mdspan<int, std::extents<size_t, std::dynamic_extent, std::dynamic_extent>,
    // std::layout_right, std::default_accessor<int>> matrix(data.data(), rows, cols);

    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            int value = static_cast<int>((i * cols) + j);
            matrix[i, j] = value; // 修改matrix[i, j],实际上就是修改data中对应位置的元素
        }
    }

    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            std::cout << matrix[i, j] << ", "; // 支持多维下标语法
        }
        std::cout << "\n";
    }
    // 0, 1, 2, 3,
    // 4, 5, 6, 7,
    // 8, 9, 10, 11,

    std::cout << "rank: " << matrix.rank() << "\n"; // rank() 表示 mdspan 的维度数量，也就是数组有几个下标。// 2
    std::cout << "extent0: " << matrix.extent(0) << "\n"; // 第 0 维长度：3// 3
    std::cout << "extent1: " << matrix.extent(1) << "\n"; // 第 1 维长度：4// 4
    std::cout << "size: " << matrix.size() << "\n"; // 12
    std::cout << "stride 0: " << matrix.stride(0)
              << "\n"; // 第 0 维移动一格，需要跨过多少个底层元素 // 4
    std::cout << "stride 1: " << matrix.stride(1)
              << "\n"; // 第 1 维移动一格，需要跨过多少个底层元素 // 1

    auto matrix2 = std::mdspan{ data.data(), 2, 3, 2 };
    std::cout << "matrix2 rank: " << matrix2.rank()
              << std::endl; // rank() 表示 mdspan 的维度数量，也就是数组有几个下标。
}
int main() {
    test_mdspan();
}