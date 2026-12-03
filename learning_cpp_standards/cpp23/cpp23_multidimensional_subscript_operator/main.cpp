// C++23中的多维下标运算符的使用
// https://blog.csdn.net/fengbingchun/article/details/170290536
// C++23对下标运算符operator[]进行了重要扩展：允许在一次下标运算中传递零个或多个参数，也支持变长参数，
// 从而更自然地访问二维、三维或更高维的数据，这项特性称为Multidimensional
// Subscript Operator(多维下标运算符)。在C++23之前，operator[]只能接收一个参数(下标)。

#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

namespace multidimensional_subscript_operator_ {
    template<typename T>
    class Martix {
    private:
        std::size_t rows_{ 0 };
        std::size_t cols_{ 0 };
        std::vector<T> data_{};

    public:
        Martix(std::size_t rows, std::size_t cols) : rows_(rows), cols_(cols), data_(rows * cols) {}
        T &operator[](std::size_t row, std::size_t col) {
            assert(row < rows_);
            assert(col < cols_);
            return data_[(row * cols_) + col];
        }
        const T &operator[](std::size_t row, std::size_t col) const {
            assert(row < rows_);
            assert(col < cols_);
            return data_[(row * cols_) + col];
        }
        std::size_t rows() const {
            return rows_;
        }
        std::size_t cols() const {
            return cols_;
        }
    };

    template<typename T, std::size_t Z, std::size_t Y, std::size_t X>
    class Array3D {
    public:
        T &operator[](std::size_t z, std::size_t y, std::size_t x) {
            assert(x < X and y < Y and z < Z);
            return data_[(z * Y * X) + (y * X) + x];
        }
        const T &operator[](std::size_t z, std::size_t y, std::size_t x) const {
            assert(x < X and y < Y and z < Z);
            return data_[(z * Y * X) + (y * X) + x];
        }

    private:
        std::array<T, X * Y * Z> data_{};
    };

    void test_multidimensional_subscript_operator() {
        Martix<int> mat{ 3, 4 };
        for (std::size_t r = 0; r < mat.rows(); r++) {
            for (std::size_t c = 0; c < mat.cols(); c++) {
                mat[r, c] = static_cast<int>((r * 8) + c);
            }
        }

        for (std::size_t r = 0; r < mat.rows(); r++) {
            for (std::size_t c = 0; c < mat.cols(); c++) {
                std::cout << mat[r, c] << ", \t";
            }
            std::cout << "\n";
        }

        mat[2, 2] = 66;
        std::cout << "mat[2, 2]: " << mat[2, 2] << std::endl;

        const auto &cmat = mat;
        std::cout << "cmat[2, 2]: " << cmat[2, 2] << std::endl;

        Array3D<int, 4, 3, 2> arr;
        arr[3, 2, 1] = 66;
        std::cout << "arr[3, 2, 1] = " << arr[3, 2, 1] << std::endl;
        const auto &carr = arr;
        std::cout << "carr[3, 2, 1] = " << carr[3, 2, 1] << std::endl;
    }
} // namespace multidimensional_subscript_operator_
int main() {
    multidimensional_subscript_operator_::test_multidimensional_subscript_operator();
}