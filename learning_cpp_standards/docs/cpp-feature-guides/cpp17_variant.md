# cpp17_variant

> C++ 标准目录：CPP17；CMake executable target：`cpp17_variant`；源文件：`cpp17_variant/main.cpp`。

## `cpp17_variant`

**特性解析：** 用 `std::variant` 表示一组候选类型中的一个值，并进行安全访问。

**关键代码（cpp17_variant/main.cpp）：**

```cpp
// 定义：可以是 int, double 或 string
        std::variant<int, double, std::string> v;

        // 1. 默认状态：由于 int 是第一个类型，v 初始化为 0
        std::cout << "Index: " << v.index() << ", value: " << std::get<int>(v) << "\n";
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 把有限候选类型列为 std::variant<A,B,...>，用 std::visit 对所有当前替代类型统一分发，或用 get_if 安全探测。访问无效类型的 get 会抛 bad_variant_access，设计 visitor 时覆盖全部分支。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_variant
.\build\mingw\bin\cpp17_variant.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料介绍 variant 的候选类型集合和 std::visit 分发方式；访问不匹配类型的 get 会报告异常。

**原始参考：** [原始教程](https://subingwen.cn/cpp/variant/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_variant/main.cpp 第 14 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_variant/main.cpp#L14)。

---

**博客仓库 Markdown：** [查看 cpp17_variant.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_variant.md)。
