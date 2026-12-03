# cpp17_constexpr_if

> C++ 标准目录：CPP17；CMake executable target：`cpp17_constexpr_if`；源文件：`cpp17_constexpr_if/main.cpp`。

## `cpp17_constexpr_if`

**特性解析：** 用 `if constexpr` 在编译期选择分支，并丢弃不适用于当前类型的代码。

**关键代码（cpp17_constexpr_if/main.cpp）：**

```cpp
void processValue(const T &value) {
        if constexpr (std::is_integral_v<T>) {
            // 如果 T 是 int, long 等，这段代码保留
            std::cout << "这是整数: " << value << "*2=" << value * 2 << "\n";
        } else if constexpr (std::disjunction_v<std::is_same<T, std::string>,
                                 std::is_same<T, const std::string>>) {
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 在模板中按类型性质写 if constexpr，给不同类型选择各自有效的代码路径；未选中的依赖分支会在实例化时丢弃。普通运行时条件不能替代它，条件必须是编译期常量。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_constexpr_if
.\build\mingw\bin\cpp17_constexpr_if.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：在模板中按类型性质写 if constexpr，给不同类型选择各自有效的代码路径；未选中的依赖分支会在实例化时丢弃。普通运行时条件不能替代它，条件必须是编译期常量。

**原始参考：** [原始教程](https://subingwen.cn/cpp/constexpr-if/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_constexpr_if/main.cpp 第 42 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_constexpr_if/main.cpp#L42)。

---

**博客仓库 Markdown：** [查看 cpp17_constexpr_if.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_constexpr_if.md)。
