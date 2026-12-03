# cpp17_optional

> C++ 标准目录：CPP17；CMake executable target：`cpp17_optional`；源文件：`cpp17_optional/main.cpp`。

## `cpp17_optional`

**特性解析：** 用 `std::optional<T>` 表示可能存在、也可能缺失的一个值。

**关键代码（cpp17_optional/main.cpp）：**

```cpp
namespace ns1 {
    std::optional<int> get_data(bool should_return_data) {
        if (should_return_data) {
            return 10;
        } else {
            return std::nullopt;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 std::optional<T> 表示可能缺失的一个 T；检查 has_value()/if (opt) 后再读 *opt 或 value()，用 value_or 提供默认值。optional 不是容器，也不能表示多个结果或错误详情。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_optional
.\build\mingw\bin\cpp17_optional.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料用 optional 表示存在或缺失的单个值，并介绍 nullopt、value_or 与安全读取。

**原始参考：** [原始教程](https://subingwen.cn/cpp/optional/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_optional/main.cpp 第 30 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_optional/main.cpp#L30)。

---

**博客仓库 Markdown：** [查看 cpp17_optional.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_optional.md)。
