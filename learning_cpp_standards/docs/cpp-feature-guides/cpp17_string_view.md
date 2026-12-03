# cpp17_string_view

> C++ 标准目录：CPP17；CMake executable target：`cpp17_string_view`；源文件：`cpp17_string_view/main.cpp`。

## `cpp17_string_view`

**特性解析：** 使用不拥有字符内存的 `std::string_view` 查看字符串片段。

**生命周期要点：** string_view 不拥有字符缓冲区；视图不能比它引用的 string、数组或字面量活得更久。

**关键代码（cpp17_string_view/main.cpp）：**

```cpp
const char *cstr = "hello world c str";
        std::string_view sv1{ cstr };

        // 2. 从 std::string 构造
        std::string str = "hello std:string";
        std::string_view sv2{ str };
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 让只读字符串参数接收 std::string_view，避免为字面量和已有字符串复制或分配；视图不拥有内存，不能跨越底层字符串销毁、重分配或修改导致的失效。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_string_view
.\build\mingw\bin\cpp17_string_view.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料把 string_view 定位为非拥有字符串视图，可避免构造临时 string；调用方必须保证字符存储持续有效。

**原始参考：** [原始教程](https://subingwen.cn/cpp/string_view/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_string_view/main.cpp 第 69 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_string_view/main.cpp#L69)。

---

**博客仓库 Markdown：** [查看 cpp17_string_view.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_string_view.md)。
