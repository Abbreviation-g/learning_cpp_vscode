# cpp14_variable_templates

> C++ 标准目录：CPP14；CMake executable target：`cpp14_variable_templates`；源文件：`cpp14_variable_templates/main.cpp`。

## `cpp14_variable_templates`

**特性解析：** 用变量模板为不同类型或模板参数提供编译期常量。

**关键代码（cpp14_variable_templates/main.cpp）：**

```cpp
template <typename T>
    constexpr T pi = static_cast<T>(3.141592653589793L);
    template <typename T = double>
    constexpr T pi_2 = T(3.141592653589793L);

    // c++98/c++11模板的写法-》需要写多个特化类
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 template<class T> constexpr auto value = ... 为每种 T 定义编译期常量，并在特化或类型特征中复用；变量模板名通常加 _v 表意，注意头文件定义需遵守 ODR。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp14_variable_templates
.\build\mingw\bin\cpp14_variable_templates.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 template<class T> constexpr auto value = ... 为每种 T 定义编译期常量，并在特化或类型特征中复用；变量模板名通常加 _v 表意，注意头文件定义需遵守 ODR。

**原始参考：** [原始教程](https://subingwen.cn/cpp/variable-templates/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp14_variable_templates/main.cpp 第 17 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp14/cpp14_variable_templates/main.cpp#L17)。

---

**博客仓库 Markdown：** [查看 cpp14_variable_templates.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp14_variable_templates.md)。
