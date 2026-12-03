# cpp14_auto_decltype

> C++ 标准目录：CPP14；CMake executable target：`cpp14_auto_decltype`；源文件：`cpp14_auto_decltype/main.cpp`。

## `cpp14_auto_decltype`

**特性解析：** 展示函数返回类型推导，以及 `decltype(auto)` 对表达式类型和值类别的保留。

**关键代码（cpp14_auto_decltype/main.cpp）：**

```cpp
template <typename T, typename U>
    decltype(auto) func6(const T &t, const U &u) {
        return u + t;
    }
    auto call_func6() {
        std::string s1 = "hello";
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 让函数返回类型写 auto 并由 return 表达式推导；需要原样保留引用时写 decltype(auto)，按值返回则显式检查类型一致。多个 return 分支必须推导到兼容的同一类型。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp14_auto_decltype
.\build\mingw\bin\cpp14_auto_decltype.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：让函数返回类型写 auto 并由 return 表达式推导；需要原样保留引用时写 decltype(auto)，按值返回则显式检查类型一致。多个 return 分支必须推导到兼容的同一类型。

**原始参考：** [原始教程](https://subingwen.cn/cpp/auto-decltype/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp14_auto_decltype/main.cpp 第 81 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp14/cpp14_auto_decltype/main.cpp#L81)。

---

**博客仓库 Markdown：** [查看 cpp14_auto_decltype.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp14_auto_decltype.md)。
