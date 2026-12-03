# cpp20_source_location

> C++ 标准目录：CPP20；CMake executable target：`cpp20_source_location`；源文件：`cpp20_source_location/main.cpp`。

## `cpp20_source_location`

**特性解析：** 通过 `std::source_location` 获取调用点的文件名、行号和函数信息。

**关键代码（cpp20_source_location/main.cpp）：**

```cpp
void log(const std::source_location location = std::source_location::current()) {
        std::clog << "file: " << location.file_name() << "(" << location.line() << ":" << location.column() << "); function name: " << location.function_name()
                  << std::endl;
    }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 给日志函数设置默认参数 std::source_location::current()，在调用点自动捕获文件、行、列和函数名；将 location 作为普通默认参数传递，避免在日志函数体中重新 current() 而丢失调用点。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_source_location
.\build\mingw\bin\cpp20_source_location.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料列出 source_location 的文件、行、列和函数信息，并说明默认参数中的 current() 能保存调用点位置。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/143082167)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_source_location/main.cpp 第 13 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_source_location/main.cpp#L13)。

---

**博客仓库 Markdown：** [查看 cpp20_source_location.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_source_location.md)。
