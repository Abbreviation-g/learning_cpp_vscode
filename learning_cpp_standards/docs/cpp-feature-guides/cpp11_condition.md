# cpp11_condition

> C++ 标准目录：CPP11；CMake executable target：`cpp11_condition`；源文件：`cpp11_condition/main.cpp`。

## `cpp11_condition`

**特性解析：** 用条件变量在线程间等待和通知共享状态变化。

**关键代码（cpp11_condition/main.cpp）：**

```cpp
// 阻塞线程
                m_notfull.wait(locker);
            }
            // 将任务放入任务队列
            m_queue.push_back(x);
            cout << x << "被生产" << "\n";
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 mutex 保护共享条件，等待线程以 unique_lock 调用 cv.wait(lock, predicate)，生产者先在锁内更新状态再 notify_one/all。始终用谓词重检条件，防止虚假唤醒和通知早于等待。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_condition
.\build\mingw\bin\cpp11_condition.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 mutex 保护共享条件，等待线程以 unique_lock 调用 cv.wait(lock, predicate)，生产者先在锁内更新状态再 notify_one/all。始终用谓词重检条件，防止虚假唤醒和通知早于等待。

**原始参考：** [原始教程](https://subingwen.cn/cpp/condition/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_condition/main.cpp 第 23 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_condition/main.cpp#L23)。

---

**博客仓库 Markdown：** [查看 cpp11_condition.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_condition.md)。
