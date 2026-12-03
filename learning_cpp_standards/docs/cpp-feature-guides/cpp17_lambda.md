# cpp17_lambda

> C++ 标准目录：CPP17；CMake executable target：`cpp17_lambda`；源文件：`cpp17_lambda/main.cpp`。

## `cpp17_lambda`

**特性解析：** 展示 C++17 lambda 的扩展用法，包括 `*this` 捕获等。

**关键代码（cpp17_lambda/main.cpp）：**

```cpp
auto l4 = [i, *this] { use(i, x); }; // C++17: 拷贝 *this, 包括 x 的副本
                i = 4;
                x = 4;
                l4(); // use(3, 2) — i 和 x 都按值拷贝
            }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 C++17 的 [*this] 按值捕获当前对象快照，使闭包不再依赖原对象；适合延迟执行且需要复制状态的场景。闭包内副本默认只读，且其成员仍可能包含共享指针等浅拷贝状态。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_lambda
.\build\mingw\bin\cpp17_lambda.exe
```

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_lambda/main.cpp 第 39 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_lambda/main.cpp#L39)。

---

**博客仓库 Markdown：** [查看 cpp17_lambda.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_lambda.md)。
