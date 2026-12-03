# cpp20_compare

> C++ 标准目录：CPP20；CMake executable target：`cpp20_compare`；源文件：`cpp20_compare/main.cpp`。

## `cpp20_compare`

**特性解析：** 使用 `<compare>` 中的比较支持设施和 strong/weak/partial ordering 分类。

**关键代码（cpp20_compare/main.cpp）：**

```cpp
int x, y;
        auto operator<=>(const Point&) const = default;
    };
    constexpr std::string str1{ "abc" }, str2{ "Abc" }, str3{ "abc" };
    template <class Ord>
    void print_cmp_type() {
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 包含 <compare>，根据需要使用三向比较结果分类和 compare_three_way；为自定义类型定义 <=> 并选择 strong/weak/partial ordering。浮点数存在 NaN 时可能得到 unordered，不能假设全序。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_compare
.\build\mingw\bin\cpp20_compare.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：两篇参考分别讲 <compare> 与 <=>；结果分 strong/weak/partial ordering，浮点比较可能为 unordered。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/142434129)、[CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/140078283)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_compare/main.cpp 第 19 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_compare/main.cpp#L19)。

---

**博客仓库 Markdown：** [查看 cpp20_compare.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_compare.md)。
