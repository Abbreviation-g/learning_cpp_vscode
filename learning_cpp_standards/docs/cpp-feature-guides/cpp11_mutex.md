# cpp11_mutex

> C++ 标准目录：CPP11；CMake executable target：`cpp11_mutex`；源文件：`cpp11_mutex/main.cpp`。

## `cpp11_mutex`

**特性解析：** 用互斥锁保护共享数据，并演示锁的基本用法。

**关键代码（cpp11_mutex/main.cpp）：**

```cpp
// 使用哨兵锁管理互斥锁
        lock_guard<mutex> lock(g_num_mutex);
        ++g_num;
        cout << "id: " << id << "=>" << g_num << endl;

        this_thread::sleep_for(chrono::milliseconds(1000));
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 把共享数据访问放在 std::mutex 保护的临界区内，以 lock_guard 在作用域退出时自动解锁；读写同一状态的访问都必须遵守同一把锁。临界区保持短小，避免手动 lock/unlock 遗漏。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_mutex
.\build\mingw\bin\cpp11_mutex.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：把共享数据访问放在 std::mutex 保护的临界区内，以 lock_guard 在作用域退出时自动解锁；读写同一状态的访问都必须遵守同一把锁。临界区保持短小，避免手动 lock/unlock 遗漏。

**原始参考：** [原始教程](https://subingwen.cn/cpp/mutex/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_mutex/main.cpp 第 40 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_mutex/main.cpp#L40)。

---

**博客仓库 Markdown：** [查看 cpp11_mutex.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_mutex.md)。
