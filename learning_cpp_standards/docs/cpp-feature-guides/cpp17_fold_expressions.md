# cpp17_fold_expressions

> C++ 标准目录：CPP17；CMake executable target：`cpp17_fold_expressions`；源文件：`cpp17_fold_expressions/main.cpp`。

## `cpp17_fold_expressions`

**特性解析：** 用折叠表达式将参数包按运算符展开，简化变参模板计算。

**关键代码（cpp17_fold_expressions/main.cpp）：**

```cpp
// 或者 return (... + args);  // 一元左折叠
        return (args + ...); // 一元右折叠 // sum(1, 2, 3) -> 展开为 1 + (2 + 3)
    }
} // namespace ns1

// 1.2 折叠表达式的语法
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 (args + ...) 汇总参数包，或用 (std::cout << ... << args) 依次输出；需要支持空参数包时提供显式初始值的二元折叠。非结合运算符要确认折叠方向改变结果是否可接受。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_fold_expressions
.\build\mingw\bin\cpp17_fold_expressions.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料列出左/右、一元/二元四种折叠形态；一元空包没有通用结果，需用二元形式提供初始值。

**原始参考：** [原始教程](https://subingwen.cn/cpp/fold-expressions/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_fold_expressions/main.cpp 第 45 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_fold_expressions/main.cpp#L45)。

---

**博客仓库 Markdown：** [查看 cpp17_fold_expressions.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_fold_expressions.md)。
