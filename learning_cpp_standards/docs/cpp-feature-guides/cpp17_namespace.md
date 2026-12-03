# cpp17_namespace

> C++ 标准目录：CPP17；CMake executable target：`cpp17_namespace`；源文件：`cpp17_namespace/main.cpp`。

## `cpp17_namespace`

**特性解析：** 使用 `namespace A::B` 语法简洁地定义嵌套命名空间。

**关键代码（cpp17_namespace/main.cpp）：**

```cpp
// ==========================================
namespace NewCompany::Department::DevTeam 
{

    // 注意：这里不需要一层层括号缩进！
    void greet()
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 namespace project::detail { ... } 直接声明嵌套命名空间，减少层层缩进；为兼容旧工具链确认 C++17 模式，接口命名仍需避免过深层级。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_namespace
.\build\mingw\bin\cpp17_namespace.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 namespace project::detail { ... } 直接声明嵌套命名空间，减少层层缩进；为兼容旧工具链确认 C++17 模式，接口命名仍需避免过深层级。

**原始参考：** [原始教程](https://subingwen.cn/cpp/namespace/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_namespace/main.cpp 第 28 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_namespace/main.cpp#L28)。

---

**博客仓库 Markdown：** [查看 cpp17_namespace.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_namespace.md)。
