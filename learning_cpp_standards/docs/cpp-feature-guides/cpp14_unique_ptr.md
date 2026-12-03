# cpp14_unique_ptr

> C++ 标准目录：CPP14；CMake executable target：`cpp14_unique_ptr`；源文件：`cpp14_unique_ptr/main.cpp`。

## `cpp14_unique_ptr`

**特性解析：** 展示 `std::make_unique`、数组管理和自定义删除器等 `unique_ptr` 用法。

**标准设置：** 同一源文件的自定义 make_unique 包装器含 C++17 折叠表达式，CMake 当前没有给此 target 追加 C++17 要求；编译器差异可能影响严格 C++14 构建。

**关键代码（cpp14_unique_ptr/main.cpp）：**

```cpp
// cpp14 可以自动创建对象
        auto ptr6 = std::make_unique<int>(2);
        auto ptr7 = std::make_unique<Base>(12, "xxx");
        // make_unique创建数组,
        // 1.make_unique的参数为元素个数;
        // 2.模板参数类型必须书T[]，[]不能丢; 释放内存时通过delete[]释放内存
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 优先用 std::make_unique<T>(args...) 创建单对象，用 make_unique<T[]>(n) 管理数组；通过自定义 deleter 接管非 new/delete 资源。智能指针不可复制，只能移动。 本文件还实际调用 C++17 折叠表达式，因此当前 target 需要至少 C++17；这与 make_unique 本身从 C++14 提供是两回事。

**练习步骤：** 先运行关键代码，再调整对象构造参数、数组长度和 move 位置，观察唯一所有权如何转移以及离开作用域时资源如何释放。

**编译和运行：** 源文件实际使用的语法/标准库高于 cpp14 子工程的 C++14 设置。若只想单独演示当前源码，可从工程根目录用对应标准编译：

```powershell
g++ -std=c++17 .\cpp14\cpp14_unique_ptr\main.cpp -o .\cpp14_unique_ptr.exe
.\cpp14_unique_ptr.exe
```

这条命令与仓库中 cpp14 子工程的 CMake target 设置不同；这里使用 C++17 是为了源码中的折叠表达式。

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：优先用 std::make_unique<T>(args...) 创建单对象，用 make_unique<T[]>(n) 管理数组；通过自定义 deleter 接管非 new/delete 资源。智能指针不可复制，只能移动。 本文件还实际调用 C++17 折叠表达式，因此当前 target 需要至少 C++17；这与 make_unique 本身从 C++14 提供是两回事。

**原始参考：** [原始教程](https://subingwen.cn/cpp/unique_ptr_14/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp14_unique_ptr/main.cpp 第 36 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp14/cpp14_unique_ptr/main.cpp#L36)。

---

**博客仓库 Markdown：** [查看 cpp14_unique_ptr.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp14_unique_ptr.md)。
