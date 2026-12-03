# cpp11_using

> C++ 标准目录：CPP11；CMake executable target：`cpp11_using`；源文件：`cpp11_using/main.cpp`。

## `cpp11_using`

**特性解析：** 展示类型别名、别名模板，以及用 `using` 引入基类重载。

**关键代码（cpp11_using/main.cpp）：**

```cpp
// 使用using定义别名
    using func_int_ptr2 = int *(*)(int, double);

    static int global_number = 10;
    void call_func_int_ptr(func_int_ptr fip) {
        int *ret = fip(1, 1.0);
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 using Name = Type 声明可读类型别名，用 template<class T> using Alias = ... 定义别名模板；派生类用 using Base::func 引入被重载隐藏的基类函数。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_using
.\build\mingw\bin\cpp11_using.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 using Name = Type 声明可读类型别名，用 template<class T> using Alias = ... 定义别名模板；派生类用 using Base::func 引入被重载隐藏的基类函数。

**原始参考：** [原始教程](https://subingwen.cn/cpp/using/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_using/main.cpp 第 44 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_using/main.cpp#L44)。

---

**博客仓库 Markdown：** [查看 cpp11_using.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_using.md)。
