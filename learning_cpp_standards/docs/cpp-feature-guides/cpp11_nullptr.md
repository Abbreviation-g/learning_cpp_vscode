# cpp11_nullptr

> C++ 标准目录：CPP11；CMake executable target：`cpp11_nullptr`；源文件：`cpp11_nullptr/main.cpp`。

## `cpp11_nullptr`

**特性解析：** 使用 `nullptr` 表示空指针，避免整数 `0` 在重载解析中的歧义。

**关键代码（cpp11_nullptr/main.cpp）：**

```cpp
// func(NULL); // error: call of overloaded 'func(NULL)' is ambiguous
        func(nullptr); // func(const char *p)

        // 调用 func(const char *&p): 非 const 左值引用只能绑定到可修改的左值,
        // 因此需要一个具名的 const char * 变量(不能是字符串字面量或临时对象)。
        const char *ptr5 = "yyy";
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 nullptr 表示空指针并传给指针参数，尤其是在有整数重载的调用点；不要继续用 0 或 NULL 表达指针意图。nullptr 不能隐式转换为普通整数。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_nullptr
.\build\mingw\bin\cpp11_nullptr.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 nullptr 表示空指针并传给指针参数，尤其是在有整数重载的调用点；不要继续用 0 或 NULL 表达指针意图。nullptr 不能隐式转换为普通整数。

**原始参考：** [原始教程](https://subingwen.cn/cpp/nullptr/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_nullptr/main.cpp 第 41 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_nullptr/main.cpp#L41)。

---

**博客仓库 Markdown：** [查看 cpp11_nullptr.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_nullptr.md)。
