# cpp11_constexpr

> C++ 标准目录：CPP11；CMake executable target：`cpp11_constexpr`；源文件：`cpp11_constexpr/main.cpp`。

## `cpp11_constexpr`

**特性解析：** 用 `constexpr` 将满足条件的表达式或函数调用放到编译期求值。

**关键代码（cpp11_constexpr/main.cpp）：**

```cpp
constexpr int i2 = 520; // 是一个常量表达式
        constexpr int j2 = i2 + 1; // 是一个常量表达式
    }

    struct TS {
        int a;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 把可在编译期确定的输入传给 constexpr 函数，并用 constexpr 变量或 static_assert 消费结果；运行期输入仍可调用普通 constexpr 函数。C++11 函数体限制较严，循环和局部变量需改写为递归。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_constexpr
.\build\mingw\bin\cpp11_constexpr.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：把可在编译期确定的输入传给 constexpr 函数，并用 constexpr 变量或 static_assert 消费结果；运行期输入仍可调用普通 constexpr 函数。C++11 函数体限制较严，循环和局部变量需改写为递归。

**原始参考：** [原始教程](https://subingwen.cn/cpp/constexpr/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_constexpr/main.cpp 第 30 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_constexpr/main.cpp#L30)。

---

**博客仓库 Markdown：** [查看 cpp11_constexpr.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_constexpr.md)。
