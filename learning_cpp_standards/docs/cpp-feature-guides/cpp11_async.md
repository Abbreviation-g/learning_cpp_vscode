# cpp11_async

> C++ 标准目录：CPP11；CMake executable target：`cpp11_async`；源文件：`cpp11_async/main.cpp`。

## `cpp11_async`

**特性解析：** 通过 `std::async` 启动异步任务，并用 `std::future` 获取结果。

**关键代码（cpp11_async/main.cpp）：**

```cpp
// 调用函数直接创建线程执行任务
        future<int> f = async(
            [](int x) {
                cout << "子线程ID: " << this_thread::get_id() << "\n";
                this_thread::sleep_for(chrono::seconds(8));
                return x += 100;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用可调用对象调用 std::async(std::launch::async, fn, args...)；保留 future，在需要结果时调用 get()，只需等待则用 wait()/wait_for()。显式指定 launch policy，避免默认策略在异步启动与延迟执行之间选择。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_async
.\build\mingw\bin\cpp11_async.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用可调用对象调用 std::async(std::launch::async, fn, args...)；保留 future，在需要结果时调用 get()，只需等待则用 wait()/wait_for()。显式指定 launch policy，避免默认策略在异步启动与延迟执行之间选择。

**原始参考：** [原始教程](https://subingwen.cn/cpp/async/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_async/main.cpp 第 97 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_async/main.cpp#L97)。

---

**博客仓库 Markdown：** [查看 cpp11_async.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_async.md)。
