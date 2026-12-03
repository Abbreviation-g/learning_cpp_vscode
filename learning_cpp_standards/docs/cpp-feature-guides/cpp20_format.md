# cpp20_format

> C++ 标准目录：CPP20；CMake executable target：`cpp20_format`；源文件：`cpp20_format/main.cpp`。

## `cpp20_format`

**特性解析：** 使用 `std::format` 按格式字符串生成类型安全的文本。

**关键代码（cpp20_format/main.cpp）：**

```cpp
// std::format
    auto ret = std::format("Name is {}, value is {}", name, value);
    std::cout << ret << std::endl; // Name is Tom, value is 66.6666
    ret = std::format("Name is {1}, value is {0}", value, name);
    std::cout << ret << std::endl; // Name is Tom, value is 66.6666
    ret = std::format("Name is {1:.2s}, value is {0:.2f}", value, name);
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 std::format 生成类型安全字符串，用 format_to 写入迭代器；占位符索引和参数类型要匹配，格式错误可能抛 format_error，工具链标准库支持需单独确认。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_format
.\build\mingw\bin\cpp20_format.exe
```

使用 std::format 的 target 还要求当前编译器和标准库提供 <format> 实现。
## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料介绍 format、format_to、format_to_n、formatted_size 和 vformat；格式说明与参数类型不匹配会导致格式错误。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/142897136)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_format/main.cpp 第 38 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_format/main.cpp#L38)。

---

**博客仓库 Markdown：** [查看 cpp20_format.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_format.md)。
