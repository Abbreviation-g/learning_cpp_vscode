# cpp17_byte

> C++ 标准目录：CPP17；CMake executable target：`cpp17_byte`；源文件：`cpp17_byte/main.cpp`。

## `cpp17_byte`

**特性解析：** 使用语义上表示字节的 `std::byte`，避免把原始字节与普通整数混用。

**关键代码（cpp17_byte/main.cpp）：**

```cpp
// --- init & left shift ---
    std::byte b{ 66 }; // 66 = 0b01000010
    std::cout << "b:     " << b << "\n"; // 01000010

    std::byte b2 = b << 1;
    std::cout << "b<<1:  " << b2 << "\n"; // 10000100
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 std::byte 保存原始字节而不是字符/算术值，构造时使用花括号，位运算后用 std::to_integer<T> 转回整数。它不支持普通算术或流输出；Windows 的 byte 宏可能与 std::byte 冲突。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_byte
.\build\mingw\bin\cpp17_byte.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 std::byte 保存原始字节而不是字符/算术值，构造时使用花括号，位运算后用 std::to_integer<T> 转回整数。它不支持普通算术或流输出；Windows 的 byte 宏可能与 std::byte 冲突。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/134624568)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_byte/main.cpp 第 77 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_byte/main.cpp#L77)。

---

**博客仓库 Markdown：** [查看 cpp17_byte.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_byte.md)。
