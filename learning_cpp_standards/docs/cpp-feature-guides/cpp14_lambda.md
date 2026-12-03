# cpp14_lambda

> C++ 标准目录：CPP14；CMake executable target：`cpp14_lambda`；源文件：`cpp14_lambda/main.cpp`。

## `cpp14_lambda`

**特性解析：** 使用泛型 lambda 参数和初始化捕获，编写可复用的闭包。

**关键代码（cpp14_lambda/main.cpp）：**

```cpp
auto ch = 'c';
        auto sum = [](auto x, auto y) -> decltype(x) {
            return x + y;
        };

        std::cout << "test_lambda_14: " << sum(num, ch) << std::endl;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 auto 形参定义泛型 lambda，使闭包可接收多种类型；用初始化捕获或移动捕获转移独占资源。引用捕获只适合被调用前仍存活的对象。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp14_lambda
.\build\mingw\bin\cpp14_lambda.exe
```

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp14_lambda/main.cpp 第 29 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp14/cpp14_lambda/main.cpp#L29)。

---

**博客仓库 Markdown：** [查看 cpp14_lambda.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp14_lambda.md)。
