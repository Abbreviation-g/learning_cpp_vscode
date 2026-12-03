# cpp11_chrono

> C++ 标准目录：CPP11；CMake executable target：`cpp11_chrono`；源文件：`cpp11_chrono/main.cpp`。

## `cpp11_chrono`

**特性解析：** 使用 `std::chrono` 表示时钟、时间点和时间间隔。

**关键代码（cpp11_chrono/main.cpp）：**

```cpp
chrono::milliseconds ms{ 3 }; // 3ms
        chrono::duration<int, ratio<1000, 1>> ks{ 3 }; // 3000s
        // chrono::duration<int, ratio<1000,1>> d3{3.3}; // error
        chrono::duration<double> dd{ 6.6 }; // 6.6s
        // 使用小数表示时钟周期次数
        chrono::duration<double, std::ratio<1, 60>> hz{ 6.5 }; // 1/60*6.5 秒
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 使用 steady_clock 记录耗时起止点，用 duration_cast 转换并打印差值；用 system_clock 获取日历时间。计时应选单调时钟，避免系统时钟校准影响间隔测量。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_chrono
.\build\mingw\bin\cpp11_chrono.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：使用 steady_clock 记录耗时起止点，用 duration_cast 转换并打印差值；用 system_clock 获取日历时间。计时应选单调时钟，避免系统时钟校准影响间隔测量。

**原始参考：** [原始教程](https://subingwen.cn/cpp/chrono/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_chrono/main.cpp 第 81 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_chrono/main.cpp#L81)。

---

**博客仓库 Markdown：** [查看 cpp11_chrono.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_chrono.md)。
