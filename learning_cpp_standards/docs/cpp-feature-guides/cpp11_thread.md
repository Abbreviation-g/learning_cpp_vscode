# cpp11_thread

> C++ 标准目录：CPP11；CMake executable target：`cpp11_thread`；源文件：`cpp11_thread/main.cpp`。

## `cpp11_thread`

**特性解析：** 创建和管理 `std::thread`，并演示线程启动与汇合。

**关键代码（cpp11_thread/main.cpp）：**

```cpp
auto f1 = std::bind(func, std::placeholders::_1, std::placeholders::_2);
        thread t1(f1, 10086, "cmcc");
        auto f2 = std::bind(func1);
        thread t2(f2);

        t1.join();
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 std::thread 启动函数及参数，在对象析构前调用 join 等待完成，或明确 detach 并保证共享对象生命周期安全；给线程传引用时用 std::ref。优先用 RAII 管理线程退出路径。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_thread
.\build\mingw\bin\cpp11_thread.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 std::thread 启动函数及参数，在对象析构前调用 join 等待完成，或明确 detach 并保证共享对象生命周期安全；给线程传引用时用 std::ref。优先用 RAII 管理线程退出路径。

**原始参考：** [原始教程](https://subingwen.cn/cpp/thread/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_thread/main.cpp 第 23 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_thread/main.cpp#L23)。

---

**博客仓库 Markdown：** [查看 cpp11_thread.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_thread.md)。
