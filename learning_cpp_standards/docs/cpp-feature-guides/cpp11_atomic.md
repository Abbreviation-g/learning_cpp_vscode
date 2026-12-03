# cpp11_atomic

> C++ 标准目录：CPP11；CMake executable target：`cpp11_atomic`；源文件：`cpp11_atomic/main.cpp`。

## `cpp11_atomic`

**特性解析：** 使用原子类型执行线程间安全的读写和原子操作。

**关键代码（cpp11_atomic/main.cpp）：**

```cpp
// std::atomic<int> m_value{0};
        std::atomic_int m_value{ 0 };
    };
    void test() {
        Counter c;
        auto increment = bind(&Counter::increment, &c);
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 将单个计数器或标志声明为 std::atomic<T>，用 ++、fetch_add、load/store 在线程间共享；若多个字段要一起保持一致，改用互斥锁保护整个不变量。原子操作不代表实现一定 lock-free。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_atomic
.\build\mingw\bin\cpp11_atomic.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：将单个计数器或标志声明为 std::atomic<T>，用 ++、fetch_add、load/store 在线程间共享；若多个字段要一起保持一致，改用互斥锁保护整个不变量。原子操作不代表实现一定 lock-free。

**原始参考：** [原始教程](https://subingwen.cn/cpp/atomic/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_atomic/main.cpp 第 80 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_atomic/main.cpp#L80)。

---

**博客仓库 Markdown：** [查看 cpp11_atomic.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_atomic.md)。
