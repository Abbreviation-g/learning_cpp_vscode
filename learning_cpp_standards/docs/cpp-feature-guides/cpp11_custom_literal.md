# cpp11_custom_literal

> C++ 标准目录：CPP11；CMake executable target：`cpp11_custom_literal`；源文件：`cpp11_custom_literal/main.cpp`。

## `cpp11_custom_literal`

**特性解析：** 定义用户自定义字面量后缀，为数值或字符串字面量增加领域含义。

**关键代码（cpp11_custom_literal/main.cpp）：**

```cpp
// 1.整数参数-处理整数字面量, 千位转换为个位
    constexpr unsigned long long operator""_k(unsigned long long value) {
        return value * 1000;
    }
    // 2.浮点数参数-处理浮点数字面量， 千米转换为米
    constexpr long double operator""_km(long double value) {
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 定义带下划线后缀的字面量运算符，为数字、浮点或字符串字面量提供单位转换；字符串形式接收字符指针和长度。把后缀放入自有命名空间并保持单位转换规则明确。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_custom_literal
.\build\mingw\bin\cpp11_custom_literal.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：定义带下划线后缀的字面量运算符，为数字、浮点或字符串字面量提供单位转换；字符串形式接收字符指针和长度。把后缀放入自有命名空间并保持单位转换规则明确。

**原始参考：** [原始教程](https://subingwen.cn/cpp/user-literal/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_custom_literal/main.cpp 第 29 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_custom_literal/main.cpp#L29)。

---

**博客仓库 Markdown：** [查看 cpp11_custom_literal.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_custom_literal.md)。
