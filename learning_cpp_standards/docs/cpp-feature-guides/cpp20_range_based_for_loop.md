# cpp20_range_based_for_loop

> C++ 标准目录：CPP20；CMake executable target：`cpp20_range_based_for_loop`；源文件：`cpp20_range_based_for_loop/main.cpp`。

## `cpp20_range_based_for_loop`

**特性解析：** 在范围 `for` 循环的初始化语句中声明临时变量，限制其作用域。

**关键代码（cpp20_range_based_for_loop/main.cpp）：**

```cpp
std::array<int,5> vec{ 1, 2, 3, 4, 5 };
    for (auto n = vec.size(), m = static_cast<size_t>(0); const auto& i : vec) {
        std::cout << --n + i << "," << ++m << "; ";
    }
    std::cout << std::endl;
    for (const auto vec = std::vector{ -1, -2, -3, -4, -5 }; const auto& i : vec) {
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 把初始化语句写在范围 for 的冒号前，例如 for (auto temp = make_range(); auto& item : temp)；范围与初始化变量在循环体作用域内有效，避免引用临时对象失效。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_range_based_for_loop
.\build\mingw\bin\cpp20_range_based_for_loop.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：把初始化语句写在范围 for 的冒号前，例如 for (auto temp = make_range(); auto& item : temp)；范围与初始化变量在循环体作用域内有效，避免引用临时对象失效。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/140225550)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_range_based_for_loop/main.cpp 第 26 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_range_based_for_loop/main.cpp#L26)。

---

**博客仓库 Markdown：** [查看 cpp20_range_based_for_loop.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_range_based_for_loop.md)。
