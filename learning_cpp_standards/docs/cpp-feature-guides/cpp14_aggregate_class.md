# cpp14_aggregate_class

> C++ 标准目录：CPP14；CMake executable target：`cpp14_aggregate_class`；源文件：`cpp14_aggregate_class/main.cpp`。

## `cpp14_aggregate_class`

**特性解析：** 展示带有成员默认初始化的聚合类及其聚合初始化；本 target 另使用 C++20 `std::format`。

**标准设置：** 该 target 在 CMake 中要求 C++20（使用 std::format）；这里讨论的聚合类成员默认初始化规则本身是 C++14 示例主题。

**关键代码（cpp14_aggregate_class/main.cpp）：**

```cpp
struct Error3 {
        int x = 9; // c++11 不允许， c++14允许
        int y{ 9 }; // c++11 不允许， c++14允许
    };
    Error3 e3{ 11, 23 }; // c++14之后允许
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 在聚合成员上提供默认成员初始化，调用方仍可用花括号按字段顺序初始化并省略默认项；本 target 另外调用 std::format，因此整体编译需要 C++20 标准库实现，不能仅切到 C++14。

**练习步骤：** 先运行关键代码观察输出，再替换成员默认值和初始化项，检查省略字段的默认值及字段声明顺序。

**编译和运行：** 源文件实际使用的语法/标准库高于 cpp14 子工程的 C++14 设置。若只想单独演示当前源码，可从工程根目录用对应标准编译：

```powershell
g++ -std=c++20 .\cpp14\cpp14_aggregate_class\main.cpp -o .\cpp14_aggregate_class.exe
.\cpp14_aggregate_class.exe
```

这条命令与仓库中 cpp14 子工程的 CMake target 设置不同；std::format 还要求标准库实现该功能。

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：在聚合成员上提供默认成员初始化，调用方仍可用花括号按字段顺序初始化并省略默认项；本 target 另外调用 std::format，因此整体编译需要 C++20 标准库实现，不能仅切到 C++14。

**原始参考：** [原始教程](https://subingwen.cn/cpp/aggregate-class)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp14_aggregate_class/main.cpp 第 103 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp14/cpp14_aggregate_class/main.cpp#L103)。

---

**博客仓库 Markdown：** [查看 cpp14_aggregate_class.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp14_aggregate_class.md)。
