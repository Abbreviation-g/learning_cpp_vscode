# cpp14_constexpr

> C++ 标准目录：CPP14；CMake executable target：`cpp14_constexpr`；源文件：`cpp14_constexpr/main.cpp`。

## `cpp14_constexpr`

**特性解析：** 展示 C++14 放宽后的 `constexpr` 函数，例如允许局部变量、循环和分支。

**关键代码（cpp14_constexpr/main.cpp）：**

```cpp
//  c++14
    constexpr int factorial_14(int n) {
        int result = 1;
        for (int i = 1; i <= n; i++) {
            result *= i;
        }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 把循环、局部变量和分支放进 C++14 constexpr 函数，对常量输入在编译期求值，对普通输入仍可运行时调用；用 static_assert 验证预期结果。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp14_constexpr
.\build\mingw\bin\cpp14_constexpr.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：把循环、局部变量和分支放进 C++14 constexpr 函数，对常量输入在编译期求值，对普通输入仍可运行时调用；用 static_assert 验证预期结果。

**原始参考：** [原始教程](https://subingwen.cn/cpp/constexpr-ex/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp14_constexpr/main.cpp 第 169 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp14/cpp14_constexpr/main.cpp#L169)。

---

**博客仓库 Markdown：** [查看 cpp14_constexpr.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp14_constexpr.md)。
