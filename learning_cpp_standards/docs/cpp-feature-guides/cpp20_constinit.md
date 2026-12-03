# cpp20_constinit

> C++ 标准目录：CPP20；CMake executable target：`cpp20_constinit`；源文件：`cpp20_constinit/main.cpp`。

## `cpp20_constinit`

**特性解析：** 用 `constinit` 要求静态或线程存储期变量进行常量初始化。

**辨析：** constinit 要求静态或线程存储期对象进行常量初始化，但不会令对象本身成为 const；示例随后修改 global_counter。

**关键代码（cpp20_constinit/main.cpp）：**

```cpp
// 全局计数器，需要在程序启动前初始化为 0，但后续需要修改
    constinit int global_counter = 0;

    // constexpr 变量必须不可变
    constexpr int max_size = 100;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 对静态或 thread_local 变量写 constinit，要求其初始化为静态初始化并避免动态初始化顺序问题；变量之后仍可修改，constinit 本身不表示 const，也不能用于普通局部变量。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_constinit
.\build\mingw\bin\cpp20_constinit.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：对静态或 thread_local 变量写 constinit，要求其初始化为静态初始化并避免动态初始化顺序问题；变量之后仍可修改，constinit 本身不表示 const，也不能用于普通局部变量。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/140415414)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_constinit/main.cpp 第 14 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_constinit/main.cpp#L14)。

---

**博客仓库 Markdown：** [查看 cpp20_constinit.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_constinit.md)。
