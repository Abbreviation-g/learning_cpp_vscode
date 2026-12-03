# cpp14_binary_literal

> C++ 标准目录：CPP14；CMake executable target：`cpp14_binary_literal`；源文件：`cpp14_binary_literal/main.cpp`。

## `cpp14_binary_literal`

**特性解析：** 使用 `0b` / `0B` 二进制整数字面量，并可用数字分隔符改善可读性。

**关键代码（cpp14_binary_literal/main.cpp）：**

```cpp
// 下面是基本语法格式：
        int binary1 = 0b1010;
        int binary2 = 0B1101;
        std::cout << "Binary 1: " << binary1 << std::endl;
        std::cout << "Binary 2: " << binary2 << std::endl;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 0b/0B 写二进制整数字面量，并在位组间插入单引号分隔符增强可读性；分隔符不改变数值，也不能随意放在字面量开头或后缀边界。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp14_binary_literal
.\build\mingw\bin\cpp14_binary_literal.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 0b/0B 写二进制整数字面量，并在位组间插入单引号分隔符增强可读性；分隔符不改变数值，也不能随意放在字面量开头或后缀边界。

**原始参考：** [原始教程](https://subingwen.cn/cpp/binary-literal/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp14_binary_literal/main.cpp 第 14 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp14/cpp14_binary_literal/main.cpp#L14)。

---

**博客仓库 Markdown：** [查看 cpp14_binary_literal.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp14_binary_literal.md)。
