# cpp17_shared_mutex

> C++ 标准目录：CPP17；CMake executable target：`cpp17_shared_mutex`；源文件：`cpp17_shared_mutex/main.cpp`。

## `cpp17_shared_mutex`

**特性解析：** 使用 `std::shared_mutex` 支持多读者共享锁和写者独占锁。

**关键代码（cpp17_shared_mutex/main.cpp）：**

```cpp
// std::shared_lock 在构造时自动调用 lock_shared()
            std::shared_lock<std::shared_mutex> lock{ rw_mutex };
            auto it = data.find(key);
            if (it != data.end()) {
                value = it->second;
                return true;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 读者用 shared_lock 获得共享访问，写者用 unique_lock 独占访问；所有共享数据读写都必须遵守同一把 shared_mutex。适合读多写少，不保证读写公平。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_shared_mutex
.\build\mingw\bin\cpp17_shared_mutex.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料比较 C++14 带超时共享锁和 C++17 轻量 shared_mutex，并说明 shared_lock 读、unique_lock 写的约定。

**原始参考：** [原始教程](https://subingwen.cn/cpp/shared_mutex/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_shared_mutex/main.cpp 第 59 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_shared_mutex/main.cpp#L59)。

---

**博客仓库 Markdown：** [查看 cpp17_shared_mutex.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_shared_mutex.md)。
