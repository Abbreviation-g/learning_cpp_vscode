# cpp17_inline_variables

> C++ 标准目录：CPP17；CMake executable target：`cpp17_inline_variables`；源文件：`cpp17_inline_variables/main.cpp`、`cpp17_inline_variables/constants.cpp`。

## `cpp17_inline_variables`

**特性解析：** 定义可安全放在头文件中的 inline 变量，避免多翻译单元重复定义。

**关键代码（cpp17_inline_variables/constants.hpp）：**

```cpp
constexpr int SIZE2 = 100; // 自动是 inline 的
inline constexpr int SIZE3 = 100; // 可以同时使用：inline constexpr（有些编译器可能需要）

// 内联变量与 constexpr 的关系：
// constexpr 变量隐式具有 inline 属性（从 C++17 开始）
// constexpr 强调编译期常量，inline 强调单一定义
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 在头文件中的命名空间变量或类静态成员上写 inline 并给一个定义，供多个翻译单元共同包含；它解决 ODR 多定义问题，不等于变量不可修改。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_inline_variables
.\build\mingw\bin\cpp17_inline_variables.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料说明 inline 变量可定义在头文件中，由程序多个翻译单元共享一个实体，解决多重定义问题。

**原始参考：** [原始教程](https://subingwen.cn/cpp/inline-variables/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_inline_variables/constants.hpp 第 20 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_inline_variables/constants.hpp#L20)；同一 target 还编译 `cpp17_inline_variables/main.cpp`、`cpp17_inline_variables/constants.cpp`。

---

**博客仓库 Markdown：** [查看 cpp17_inline_variables.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_inline_variables.md)。
