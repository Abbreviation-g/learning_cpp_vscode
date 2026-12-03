# cpp20_constraint

> C++ 标准目录：CPP20；CMake executable target：`cpp20_constraint`；源文件：`cpp20_constraint/main.cpp`、`cpp20_constraint/my_concept.cpp`。

## `cpp20_constraint`

**特性解析：** 用 requires 子句和 requires-expression 将模板参数的类型要求写进声明，使无效调用在约束检查阶段被排除。

**关键代码（cpp20_constraint/main.cpp）：**

```cpp
template <typename T>
        requires std::is_integral_v<T> || std::is_floating_point_v<T>
    void print_value(T value) {
        std::cout << "value is: " << value << std::endl;
    }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 requires 子句表达模板要求，或用 requires-expression 检查表达式是否有效；多个原子约束可用 &&/|| 组合。让约束与函数声明紧邻，并避免在约束里触发昂贵模板实例化。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_constraint
.\build\mingw\bin\cpp20_constraint.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 requires 子句表达模板要求，或用 requires-expression 检查表达式是否有效；多个原子约束可用 &&/|| 组合。让约束与函数声明紧邻，并避免在约束里触发昂贵模板实例化。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/141526951)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_constraint/main.cpp 第 29 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_constraint/main.cpp#L29)；同一 target 还编译 `cpp20_constraint/my_concept.cpp`。

---

**博客仓库 Markdown：** [查看 cpp20_constraint.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_constraint.md)。
