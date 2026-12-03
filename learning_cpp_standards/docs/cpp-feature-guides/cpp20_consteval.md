# cpp20_consteval

> C++ 标准目录：CPP20；CMake executable target：`cpp20_consteval`；源文件：`cpp20_consteval/main.cpp`。

## `cpp20_consteval`

**特性解析：** 用 `consteval` 声明立即函数，要求调用在编译期完成求值。

**关键代码（cpp20_consteval/main.cpp）：**

```cpp
}
    consteval int fib(int n) {
        if (n <= 1) {
            return n;
        }
        return fib1(n - 1) + fib1(n - 2);
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 把必须编译期执行的辅助函数声明为 consteval，并只传可形成常量表达式的实参；对运行期输入应改为 constexpr 或普通函数。consteval 函数不能与 constexpr 同时声明。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_consteval
.\build\mingw\bin\cpp20_consteval.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：把必须编译期执行的辅助函数声明为 consteval，并只传可形成常量表达式的实参；对运行期输入应改为 constexpr 或普通函数。consteval 函数不能与 constexpr 同时声明。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/140415144)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_consteval/main.cpp 第 61 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_consteval/main.cpp#L61)。

---

**博客仓库 Markdown：** [查看 cpp20_consteval.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_consteval.md)。
