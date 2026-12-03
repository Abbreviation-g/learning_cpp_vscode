# cpp20_concepts

> C++ 标准目录：CPP20；CMake executable target：`cpp20_concepts`；源文件：`cpp20_concepts/main.cpp`。

## `cpp20_concepts`

**特性解析：** 用 concept 描述模板参数要求，并让约束参与重载选择和错误诊断。

**关键代码（cpp20_concepts/main.cpp）：**

```cpp
void try_swap(T&& t, U&& u)
        requires std::swappable_with<T, U>
    {
        std::swap(std::forward<T>(t), std::forward<U>(u));
        std::cout << "Swap successful.\n";
    }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 在 <concepts> 中选 integral、same_as、regular_invocable 等标准 concept，或定义 concept 约束模板参数；把需求写在函数声明上可让不匹配的重载退出候选集并改善诊断。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_concepts
.\build\mingw\bin\cpp20_concepts.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料按类型关系、比较、对象和可调用对象列出标准 concepts，可直接用于模板类型约束。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/142618418)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_concepts/main.cpp 第 138 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_concepts/main.cpp#L138)。

---

**博客仓库 Markdown：** [查看 cpp20_concepts.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_concepts.md)。
