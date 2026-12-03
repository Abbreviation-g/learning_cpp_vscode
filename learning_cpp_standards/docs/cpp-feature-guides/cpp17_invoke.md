# cpp17_invoke

> C++ 标准目录：CPP17；CMake executable target：`cpp17_invoke`；源文件：`cpp17_invoke/main.cpp`。

## `cpp17_invoke`

**特性解析：** 用统一的 `std::invoke` 调用函数、函数对象、成员函数或成员指针。

**关键代码（cpp17_invoke/main.cpp）：**

```cpp
// --- 调用普通函数 ---
        std::invoke(print_hello, "allice");
        // --- 调用 Lambda 表达式 ---
        auto lambda = [](double d) {
            std::cout << "Pi = " << d << std::endl;
        };
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 在泛型封装中用 std::invoke(f, args...) 统一调用普通函数、函数对象、成员函数和成员指针，并接收其返回值；包含 functional，传成员函数时按规则传对象或指针。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_invoke
.\build\mingw\bin\cpp17_invoke.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料将 std::invoke 描述为统一调用函数、函数对象、成员函数或成员指针的标准接口。

**原始参考：** [原始教程](https://subingwen.cn/cpp/invoke/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_invoke/main.cpp 第 27 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_invoke/main.cpp#L27)。

---

**博客仓库 Markdown：** [查看 cpp17_invoke.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_invoke.md)。
