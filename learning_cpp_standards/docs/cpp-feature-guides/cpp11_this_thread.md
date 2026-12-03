# cpp11_this_thread

> C++ 标准目录：CPP11；CMake executable target：`cpp11_this_thread`；源文件：`cpp11_this_thread/main.cpp`。

## `cpp11_this_thread`

**特性解析：** 使用 `std::this_thread` 获取当前线程信息、休眠或让出执行权。

**关键代码（cpp11_this_thread/main.cpp）：**

```cpp
for (int i = 0; i < 10; ++i) {
            this_thread::sleep_for(chrono::seconds(1));
            cout << "子线程: " << this_thread::get_id() << ", i = " << i << endl;
        }
    }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 this_thread::get_id 获取线程标识，sleep_for/sleep_until 等待一段时间，yield 让出当前执行机会；yield 不保证调度器会立即运行某个特定线程。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_this_thread
.\build\mingw\bin\cpp11_this_thread.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 this_thread::get_id 获取线程标识，sleep_for/sleep_until 等待一段时间，yield 让出当前执行机会；yield 不保证调度器会立即运行某个特定线程。

**原始参考：** [原始教程](https://subingwen.cn/cpp/this_thread/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_this_thread/main.cpp 第 24 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_this_thread/main.cpp#L24)。

---

**博客仓库 Markdown：** [查看 cpp11_this_thread.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_this_thread.md)。
