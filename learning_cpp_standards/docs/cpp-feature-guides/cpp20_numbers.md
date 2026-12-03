# cpp20_numbers

> C++ 标准目录：CPP20；CMake executable target：`cpp20_numbers`；源文件：`cpp20_numbers/main.cpp`。

## `cpp20_numbers`

**特性解析：** 使用 `<numbers>` 中的标准数学常量，例如圆周率和自然对数底。

**关键代码（cpp20_numbers/main.cpp）：**

```cpp
void test_numbers() {
        std::cout << "pi: " << std::numbers::pi << "," << std::numbers::pi_v<float> << std::endl; // pi: 3.14159,3.14159
        std::cout << "inv_pi: " << std::numbers::inv_pi << "," << std::numbers::inv_pi_v<float> << std::endl; // inv_pi: 0.31831,0.31831
        std::cout << "e: " << std::numbers::e << "," << std::numbers::e_v<double> << std::endl; // e: 2.71828,2.71828
        std::cout << "log2e: " << std::numbers::log2e << "," << std::numbers::log2e_v<long double> << std::endl; // log2e: 1.4427,1.4427
        std::cout << "ln2: " << std::numbers::ln2 << "," << std::numbers::ln2_v<float> << std::endl; // ln2: 0.693147,0.693147
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 包含 <numbers> 使用 std::numbers::pi、e 等常量，需要 float 或 long double 时选择对应的 _v<T> 变量模板；默认未带类型后缀的常量为 double。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_numbers
.\build\mingw\bin\cpp20_numbers.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：包含 <numbers> 使用 std::numbers::pi、e 等常量，需要 float 或 long double 时选择对应的 _v<T> 变量模板；默认未带类型后缀的常量为 double。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/142897339)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_numbers/main.cpp 第 36 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_numbers/main.cpp#L36)。

---

**博客仓库 Markdown：** [查看 cpp20_numbers.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_numbers.md)。
