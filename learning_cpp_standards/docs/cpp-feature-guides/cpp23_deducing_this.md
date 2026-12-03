# cpp23_deducing_this

> C++ 标准目录：CPP23；CMake executable target：`cpp23_deducing_this`；源文件：`cpp23_deducing_this/main.cpp`。

## `cpp23_deducing_this`

**特性解析：** 通过显式对象参数 this Self&& 让成员函数根据调用对象推导类型和值类别，减少 const/&/&& 重载；同一机制也可用于递归 lambda。

**关键代码（cpp23_deducing_this/main.cpp）：**

```cpp
template<typename Self>
        auto &&get(this Self &&self) { // 此一个函数可替代上面4种重载版本
            constexpr bool is_const = std::is_const_v<std::remove_reference_t<Self>>;
            constexpr bool is_lvalue = std::is_lvalue_reference_v<Self>;

            if constexpr (!is_const && is_lvalue) {
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 将成员函数形参声明为 this Self&& self，让同一个模板成员按调用对象推导 const 与值类别；在递归 lambda 中显式传入自身参数。使用前确认编译器开启 C++23 支持。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp23_deducing_this
.\build\mingw\bin\cpp23_deducing_this.exe
```

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp23_deducing_this/main.cpp 第 69 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp23/cpp23_deducing_this/main.cpp#L69)。

---

**博客仓库 Markdown：** [查看 cpp23_deducing_this.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp23_deducing_this.md)。
