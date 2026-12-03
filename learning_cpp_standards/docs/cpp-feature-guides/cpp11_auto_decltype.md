# cpp11_auto_decltype

> C++ 标准目录：CPP11；CMake executable target：`cpp11_auto_decltype`；源文件：`cpp11_auto_decltype/main.cpp`。

## `cpp11_auto_decltype`

**特性解析：** 用 `auto` 推导变量类型、用 `decltype` 查询表达式类型。

**关键代码（cpp11_auto_decltype/main.cpp）：**

```cpp
int a = 10;
        decltype(a) b = a;
        decltype(a + 3.14) c = a + 3.14;
        decltype(a + b * c) d = a + b * c;
    }
    // 2.1 推导规则
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用带初始化表达式的 auto 声明局部变量；需从表达式推导声明类型时用 decltype(expr)，需保留表达式引用类别时考虑 decltype(auto)。检查括号和引用修饰，避免把引用意外推导成值。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_auto_decltype
.\build\mingw\bin\cpp11_auto_decltype.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用带初始化表达式的 auto 声明局部变量；需从表达式推导声明类型时用 decltype(expr)，需保留表达式引用类别时考虑 decltype(auto)。检查括号和引用修饰，避免把引用意外推导成值。

**原始参考：** [原始教程](https://subingwen.cn/cpp/autotype/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_auto_decltype/main.cpp 第 146 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_auto_decltype/main.cpp#L146)。

---

**博客仓库 Markdown：** [查看 cpp11_auto_decltype.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_auto_decltype.md)。
