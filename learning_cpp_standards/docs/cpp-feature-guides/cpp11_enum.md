# cpp11_enum

> C++ 标准目录：CPP11；CMake executable target：`cpp11_enum`；源文件：`cpp11_enum/main.cpp`。

## `cpp11_enum`

**特性解析：** 使用 `enum class` 定义作用域受限、不会隐式转换为整数的枚举。

**关键代码（cpp11_enum/main.cpp）：**

```cpp
using namespace std;
    enum class China {
        Shanghai,
        Dongjing,
        Beijing,
        Nanjing,
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 enum class 定义作用域枚举并按需指定底层类型；使用时写 Color::Red，在外部边界显式转换为整数。不要依靠未指定的底层宽度表达文件或网络协议布局。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_enum
.\build\mingw\bin\cpp11_enum.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 enum class 定义作用域枚举并按需指定底层类型；使用时写 Color::Red，在外部边界显式转换为整数。不要依靠未指定的底层宽度表达文件或网络协议布局。

**原始参考：** [原始教程](https://subingwen.cn/cpp/enum/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_enum/main.cpp 第 30 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_enum/main.cpp#L30)。

---

**博客仓库 Markdown：** [查看 cpp11_enum.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_enum.md)。
