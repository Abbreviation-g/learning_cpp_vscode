# cpp14_shared_lock

> C++ 标准目录：CPP14；CMake executable target：`cpp14_shared_lock`；源文件：`cpp14_shared_lock/main.cpp`。

## `cpp14_shared_lock`

**特性解析：** 用共享/独占锁演示读写并发；target 使用 C++20 `std::format`。

**标准设置：** 该 target 在 CMake 中要求 C++20（使用 std::format）；shared_timed_mutex/shared_lock 的并发示例主题来自 C++14。

**关键代码（cpp14_shared_lock/main.cpp）：**

```cpp
std::string read() const {
            std::shared_lock<std::shared_timed_mutex> locker{ m_rw_mutex };
            std::cout << "[read: " << thread_id_str() << " 线程] 正在读数据" << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(500));

            return m_data;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 读操作用 shared_lock<shared_timed_mutex> 并发持有共享锁，写操作用 unique_lock 独占访问；选择 timed API 时处理超时结果。本 target 另外使用 std::format，实际编译依赖 C++20 标准库。

**练习步骤：** 先运行关键代码，再增加读者和写者线程，观察共享读锁与独占写锁如何协调；检查所有访问共享数据的路径都使用同一把锁。

**编译和运行：** 源文件实际使用的语法/标准库高于 cpp14 子工程的 C++14 设置。若只想单独演示当前源码，可从工程根目录用对应标准编译：

```powershell
g++ -std=c++20 -pthread .\cpp14\cpp14_shared_lock\main.cpp -o .\cpp14_shared_lock.exe
.\cpp14_shared_lock.exe
```

这条命令与仓库中 cpp14 子工程的 CMake target 设置不同；std::format 还要求标准库实现该功能。

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：读操作用 shared_lock<shared_timed_mutex> 并发持有共享锁，写操作用 unique_lock 独占访问；选择 timed API 时处理超时结果。本 target 另外使用 std::format，实际编译依赖 C++20 标准库。

**原始参考：** [配套视频](https://www.bilibili.com/video/BV1HXMh62EE9/)、[原始教程](https://subingwen.cn/cpp/shared_lock/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp14_shared_lock/main.cpp 第 46 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp14/cpp14_shared_lock/main.cpp#L46)。

---

**博客仓库 Markdown：** [查看 cpp14_shared_lock.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp14_shared_lock.md)。
