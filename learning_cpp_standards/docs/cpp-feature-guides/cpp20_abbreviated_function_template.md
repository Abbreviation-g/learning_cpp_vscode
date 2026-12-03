# cpp20_abbreviated_function_template

> C++ 标准目录：CPP20；CMake executable target：`cpp20_abbreviated_function_template`；源文件：`cpp20_abbreviated_function_template/main.cpp`。

## `cpp20_abbreviated_function_template`

**特性解析：** 以 auto 形参简写函数模板，并可把 concept 写在 auto 前作为类型约束；编译器仍会为每组推导类型生成模板特化。

**关键代码（cpp20_abbreviated_function_template/main.cpp）：**

```cpp
concept C4 = std::is_integral_v<T> && std::is_unsigned_v<T> && sizeof(T) < sizeof(int);
    void f1(auto); // same as template<class T> void f1(T)
    void f2(C1 auto); // same as template<C1 T> void f2(T), if C1 is a concept
    void f3(C2 auto...); // same as template<C2... Ts> void f3(Ts...), if C2 is a concept
    void f4(const C3 auto*, C4 auto&); // same as template<C3 T, C4 U> void f4(const T*, U&);
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 将模板函数参数写成 auto，例如 auto twice(auto value)，需要约束时写 concept auto；编译器会按参数组合生成函数模板特化。多参数需同类型时显式写 concept 或 requires 限制。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_abbreviated_function_template
.\build\mingw\bin\cpp20_abbreviated_function_template.exe
```

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_abbreviated_function_template/main.cpp 第 21 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_abbreviated_function_template/main.cpp#L21)。

---

**博客仓库 Markdown：** [查看 cpp20_abbreviated_function_template.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_abbreviated_function_template.md)。
