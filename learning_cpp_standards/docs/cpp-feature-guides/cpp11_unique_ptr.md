# cpp11_unique_ptr

> C++ 标准目录：CPP11；CMake executable target：`cpp11_unique_ptr`；源文件：`cpp11_unique_ptr/main.cpp`。

## `cpp11_unique_ptr`

**特性解析：** 用 `std::unique_ptr` 表达独占所有权，并通过移动转移资源。

**关键代码（cpp11_unique_ptr/main.cpp）：**

```cpp
// 通过构造函数初始化
        unique_ptr<int> ptr1{ new int{ 11 } };
        // 通过移动构造初始化
        unique_ptr<int> ptr2 = std::move(ptr1);
        // 通过reset初始化
        ptr2.reset(new int{ 12 });
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 std::unique_ptr<T> 独占管理对象，通过 std::move 转交唯一所有权；需要数组时使用对应数组形式和 []，自定义资源用 deleter。C++11 没有 make_unique，原始 new 的构造顺序需谨慎。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_unique_ptr
.\build\mingw\bin\cpp11_unique_ptr.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 std::unique_ptr<T> 独占管理对象，通过 std::move 转交唯一所有权；需要数组时使用对应数组形式和 []，自定义资源用 deleter。C++11 没有 make_unique，原始 new 的构造顺序需谨慎。

**原始参考：** [原始教程](https://subingwen.cn/cpp/unique_ptr/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_unique_ptr/main.cpp 第 42 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_unique_ptr/main.cpp#L42)。

---

**博客仓库 Markdown：** [查看 cpp11_unique_ptr.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_unique_ptr.md)。
