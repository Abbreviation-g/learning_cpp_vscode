# cpp20_template_variable

> C++ 标准目录：CPP20；CMake executable target：`cpp20_template_variable`；源文件：`cpp20_template_variable/main.cpp`。

## `cpp20_template_variable`

**特性解析：** 演示 C++20 非类型模板参数扩展，包括浮点值和满足 structural type 规则的类类型对象。

**关键代码（cpp20_template_variable/main.cpp）：**

```cpp
};
    template <Foo f>
    void print_foo() {
        if constexpr (f.has_value) {
            std::cout << "value: " << f.value << std::endl;
        } else {
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 template<auto V> 统一接收编译期常量，或把满足 structural type 规则的字面类对象作为模板实参；C++20 也允许浮点 NTTP，但类型和值仍决定不同实例，类对象需满足结构类型约束。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_template_variable
.\build\mingw\bin\cpp20_template_variable.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料指出 C++20 允许浮点和 structural class 类型用作非类型模板实参；结构类对象会形成 const 模板参数对象。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/141994463)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_template_variable/main.cpp 第 28 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_template_variable/main.cpp#L28)。

---

**博客仓库 Markdown：** [查看 cpp20_template_variable.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_template_variable.md)。
