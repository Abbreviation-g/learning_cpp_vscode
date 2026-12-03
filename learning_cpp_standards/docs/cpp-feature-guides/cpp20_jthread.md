# cpp20_jthread

> C++ 标准目录：CPP20；CMake executable target：`cpp20_jthread`；源文件：`cpp20_jthread/main.cpp`。

## `cpp20_jthread`

**特性解析：** 使用 `std::jthread` 自动管理线程汇合，并演示协作式停止请求。

**关键代码（cpp20_jthread/main.cpp）：**

```cpp
std::jthread jth1(func1, 5);
    std::jthread jth2{};
    std::cout << std::format("jth1 joinable: {}; jth2 joinable: {}", jth1.joinable(), jth2.joinable()) << std::endl;
    std::cout << "jth1 id: " << jth1.get_id() << "; jth2  id: " << jth2.get_id() << std::endl;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 std::jthread 启动任务，使作用域退出时自动请求停止并 join；长循环通过 stop_token/stop_requested 协作退出，若任务忽略停止请求，析构仍会等待它结束。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_jthread
.\build\mingw\bin\cpp20_jthread.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料说明 jthread 析构先请求停止再 join；任务需要通过 stop_token 主动响应，传入引用要用 std::ref 包装。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/152172174)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_jthread/main.cpp 第 55 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_jthread/main.cpp#L55)。

---

**博客仓库 Markdown：** [查看 cpp20_jthread.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_jthread.md)。
