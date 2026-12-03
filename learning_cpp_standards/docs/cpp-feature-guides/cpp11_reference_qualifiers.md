# cpp11_reference_qualifiers

> C++ 标准目录：CPP11；CMake executable target：`cpp11_reference_qualifiers`；源文件：`cpp11_reference_qualifiers/main.cpp`。

## `cpp11_reference_qualifiers`

**特性解析：** 使用成员函数引用限定符区分左值与右值对象调用；示例让左值返回内部引用，让临时对象返回字符串值，从而避免悬空引用。

**关键代码（cpp11_reference_qualifiers/main.cpp）：**

```cpp
// 左值调用：安全，对象存活，返回引用
            const std::string &data() const & {
                return text_;
            }
            // 右值调用：对象即将销毁，返回拷贝，避免悬空
            std::string data() && {
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 在成员函数末尾加 & 或 &&，分别限制其由左值或右值对象调用；把临时对象路径设计为返回值，避免返回内部引用。该模式适合区分可变对象与短生命周期对象的接口。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_reference_qualifiers
.\build\mingw\bin\cpp11_reference_qualifiers.exe
```

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_reference_qualifiers/main.cpp 第 69 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_reference_qualifiers/main.cpp#L69)。

---

**博客仓库 Markdown：** [查看 cpp11_reference_qualifiers.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_reference_qualifiers.md)。
