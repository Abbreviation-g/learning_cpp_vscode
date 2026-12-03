# cpp17_aggregate

> C++ 标准目录：CPP17；CMake executable target：`cpp17_aggregate`；源文件：`cpp17_aggregate/main.cpp`。

## `cpp17_aggregate`

**特性解析：** 展示含基类的聚合类型如何进行聚合初始化。

**关键代码（cpp17_aggregate/main.cpp）：**

```cpp
std::cout << "Derived is aggregate: "
                  << std::is_aggregate_v<Derived> << std::endl; // true (C++17)
        std::cout << "NonDerived is aggregate: "
                  << std::is_aggregate_v<NonDerived> << std::endl; // false
        std::cout << "NonDerived1 is aggregate: "
                  << std::is_aggregate_v<NonDerived1> << std::endl; // false
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 让基类和派生类都满足聚合条件后，按先基类子对象、再派生成员的顺序用花括号初始化；用 std::is_aggregate<T> 做编译期检查。需要复杂校验或私有状态时改用构造函数。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_aggregate
.\build\mingw\bin\cpp17_aggregate.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：让基类和派生类都满足聚合条件后，按先基类子对象、再派生成员的顺序用花括号初始化；用 std::is_aggregate<T> 做编译期检查。需要复杂校验或私有状态时改用构造函数。

**原始参考：** [原始教程](https://subingwen.cn/cpp/aggregate17/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_aggregate/main.cpp 第 30 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_aggregate/main.cpp#L30)。

---

**博客仓库 Markdown：** [查看 cpp17_aggregate.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_aggregate.md)。
