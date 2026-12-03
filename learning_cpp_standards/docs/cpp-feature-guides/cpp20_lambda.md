# cpp20_lambda

> C++ 标准目录：CPP20；CMake executable target：`cpp20_lambda`；源文件：`cpp20_lambda/main.cpp`。

## `cpp20_lambda`

**特性解析：** 展示 C++20 显式捕获 this 的写法，并与按值复制当前对象的 *this 捕获比较；后者的闭包持有对象副本。

**辨析：** 显式 this 捕获是 C++20 写法；按值捕获 *this 已在 C++17 出现，示例用两种方式对照对象所有权。

**关键代码（cpp20_lambda/main.cpp）：**

```cpp
// auto change1 = [=] { // bad
            auto change1 = [=, this] { // good, this: reference
                this->x = 11;
            };
            change1();
            std::cout << "x: " << x << std::endl;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 [=, this] 明确按值捕获其他变量但借用当前对象，用 [=, *this] 把当前对象复制进闭包；保存闭包到异步任务时评估原对象生命周期和副本语义。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_lambda
.\build\mingw\bin\cpp20_lambda.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：参考介绍显式捕获 this、复制当前对象的 *this、lambda 模板形参和参数包捕获。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/141787122)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_lambda/main.cpp 第 13 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_lambda/main.cpp#L13)。

---

**博客仓库 Markdown：** [查看 cpp20_lambda.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_lambda.md)。
