# cpp20_coroutines

> C++ 标准目录：CPP20；CMake executable target：`cpp20_coroutines`；源文件：`cpp20_coroutines/main.cpp`、`cpp20_coroutines/fibonaccci.cpp`、`cpp20_coroutines/fibonacci_coroutinue.cpp`、`cpp20_coroutines/event_loop.cpp`。

## `cpp20_coroutines`

**特性解析：** 使用协程机制及 `co_await` / `co_yield` 支持挂起与恢复；该 target 由多个源文件组成。

**协议要点：** 协程需要由返回类型提供 promise_type，并通过 co_await/co_yield/co_return 与 awaiter/promise 协议配合；此 target 是多源文件示例。

**关键代码（cpp20_coroutines/main.cpp）：**

```cpp
CoroManager coro_function(void) {
        int ret = co_await MyAwaiter{};
        std::cout << "协程结果: " << ret << std::endl;
        co_return;
    }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 协程函数使用 co_await/co_yield/co_return 挂起、产出或结束，但语法本身不提供 task 类型；必须配套实现 promise_type、awaiter 与调度/恢复策略。先阅读 target 的辅助头文件及调用驱动。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_coroutines
.\build\mingw\bin\cpp20_coroutines.exe
```

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_coroutines/main.cpp 第 622 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_coroutines/main.cpp#L622)；同一 target 还编译 `cpp20_coroutines/fibonaccci.cpp`、`cpp20_coroutines/fibonacci_coroutinue.cpp`、`cpp20_coroutines/event_loop.cpp`。

---

**博客仓库 Markdown：** [查看 cpp20_coroutines.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_coroutines.md)。
