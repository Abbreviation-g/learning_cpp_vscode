# cpp17_template_auto

> C++ 标准目录：CPP17；CMake executable target：`cpp17_template_auto`；源文件：`cpp17_template_auto/main.cpp`。

## `cpp17_template_auto`

**特性解析：** 在非类型模板参数中使用 `auto`，让编译器推导常量参数类型。

**关键代码（cpp17_template_auto/main.cpp）：**

```cpp
// size_t，只要它能用，编译器就会帮我们搞定。
    template <auto Value>
    class MyClass { // 类定义
    };
    // 用于函数模板
    template <auto Value>
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 写 template<auto Value> 让常量模板参数类型由实参推导，适合枚举值、整数和指针等类型统一抽象；同一实例仍由模板参数类型和值共同区分。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_template_auto
.\build\mingw\bin\cpp17_template_auto.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料说明 C++17 的 auto 非类型模板参数会从实参推导常量类型，指针参数还必须满足地址/链接限制。

**原始参考：** [原始教程](https://subingwen.cn/cpp/template-auto/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_template_auto/main.cpp 第 27 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_template_auto/main.cpp#L27)。

---

**博客仓库 Markdown：** [查看 cpp17_template_auto.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_template_auto.md)。
