# cpp11_default_delete

> C++ 标准目录：CPP11；CMake executable target：`cpp11_default_delete`；源文件：`cpp11_default_delete/main.cpp`。

## `cpp11_default_delete`

**特性解析：** 用 `= default` 请求默认实现、用 `= delete` 明确禁用函数。

**关键代码（cpp11_default_delete/main.cpp）：**

```cpp
public:
        Base() = default;
        Base(const Base &obj) = default;
        Base(Base &&obj) = default;
        Base &operator=(const Base &obj) = default;
        Base &operator=(Base &&obj) = default;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 在类声明中对需编译器生成的特殊成员函数写 = default，对不允许的复制、赋值或构造函数写 = delete；用它明确对象所有权策略。检查自定义析构/构造后隐式移动操作的生成规则。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_default_delete
.\build\mingw\bin\cpp11_default_delete.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：在类声明中对需编译器生成的特殊成员函数写 = default，对不允许的复制、赋值或构造函数写 = delete；用它明确对象所有权策略。检查自定义析构/构造后隐式移动操作的生成规则。

**原始参考：** [原始教程](https://subingwen.cn/cpp/default-delete/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_default_delete/main.cpp 第 42 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_default_delete/main.cpp#L42)。

---

**博客仓库 Markdown：** [查看 cpp11_default_delete.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_default_delete.md)。
