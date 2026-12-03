# cpp17_u8_0x_literal

> C++ 标准目录：CPP17；CMake executable target：`cpp17_u8_0x_literal`；源文件：`cpp17_u8_0x_literal/main.cpp`。

## `cpp17_u8_0x_literal`

**特性解析：** 演示 UTF-8 字符串字面量和十六进制浮点数字面量。

**关键代码（cpp17_u8_0x_literal/main.cpp）：**

```cpp
auto s1 = u8"Hello"s; // UTF-8字符串
        auto s2 = u8"你好世界"s; // UTF-8中文字符串
        auto s3 = u8"😀 Hello"s; // 带表情的字符串

        // 写法 A：普通字符串（"本地模式"）
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 0x1.8p+1 这类十六进制浮点字面量精确表达二进制浮点值；C++17 的 u8 字符串仍是 char 存储，C++20 才改为 char8_t，跨版本接口需处理类型差异。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_u8_0x_literal
.\build\mingw\bin\cpp17_u8_0x_literal.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 0x1.8p+1 这类十六进制浮点字面量精确表达二进制浮点值；C++17 的 u8 字符串仍是 char 存储，C++20 才改为 char8_t，跨版本接口需处理类型差异。

**原始参考：** [原始教程](https://subingwen.cn/cpp/u8_0x_literal/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_u8_0x_literal/main.cpp 第 15 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_u8_0x_literal/main.cpp#L15)。

---

**博客仓库 Markdown：** [查看 cpp17_u8_0x_literal.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_u8_0x_literal.md)。
