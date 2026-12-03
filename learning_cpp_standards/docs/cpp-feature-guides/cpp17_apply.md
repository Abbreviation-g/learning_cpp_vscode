# cpp17_apply

> C++ 标准目录：CPP17；CMake executable target：`cpp17_apply`；源文件：`cpp17_apply/main.cpp`。

## `cpp17_apply`

**特性解析：** 用 `std::apply` 将 tuple 元素展开为函数参数，并演示 tuple 构造辅助函数。

**关键代码（cpp17_apply/main.cpp）：**

```cpp
std::tuple<int, int> t1{ 10, 20 };
        std::apply(add, t1);

        std::tuple<int, std::string, double> t2{ 101, "allice", 99.9 };
        std::apply(print_info, t2);
    }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 std::apply(callable, tuple) 把 tuple/pair/array 的元素展开成函数实参，适合把结构化数据转发给既有函数；返回引用时也会保留引用语义。传入 tuple 的生命周期必须覆盖调用。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_apply
.\build\mingw\bin\cpp17_apply.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：参考资料说明 std::apply 会将 tuple-like 对象展开为可调用对象的参数，也保留被调用结果的引用属性。

**原始参考：** [原始教程](https://subingwen.cn/cpp/apply/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_apply/main.cpp 第 43 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_apply/main.cpp#L43)。

---

**博客仓库 Markdown：** [查看 cpp17_apply.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_apply.md)。
