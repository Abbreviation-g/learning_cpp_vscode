# cpp14_custom_literal

> C++ 标准目录：CPP14；CMake executable target：`cpp14_custom_literal`；源文件：`cpp14_custom_literal/main.cpp`。

## `cpp14_custom_literal`

**特性解析：** 演示 C++14 对自定义字面量的扩展，包括更灵活的字面量运算符形式。

**关键代码（cpp14_custom_literal/main.cpp）：**

```cpp
// 原始字面量还是用来处理原始字符序列，和字符串字面量一样，只是不需要指定字符串长度。
    std::chrono::seconds operator""_s(const char *str) {
        try {
            int i = std::stoi(str);
            return std::chrono::seconds(i);
        } catch (const std::invalid_argument &e) {
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 在 C++14 中使用模板化字面量运算符或原始字符包处理更灵活的字面量文本；单位后缀仍采用用户自定义命名规则，优先返回强类型单位而非裸数字。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp14_custom_literal
.\build\mingw\bin\cpp14_custom_literal.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：在 C++14 中使用模板化字面量运算符或原始字符包处理更灵活的字面量文本；单位后缀仍采用用户自定义命名规则，优先返回强类型单位而非裸数字。

**原始参考：** [原始教程](https://subingwen.cn/cpp/user-literal/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp14_custom_literal/main.cpp 第 25 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp14/cpp14_custom_literal/main.cpp#L25)。

---

**博客仓库 Markdown：** [查看 cpp14_custom_literal.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp14_custom_literal.md)。
