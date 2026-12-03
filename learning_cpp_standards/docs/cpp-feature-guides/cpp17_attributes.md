# cpp17_attributes

> C++ 标准目录：CPP17；CMake executable target：`cpp17_attributes`；源文件：`cpp17_attributes/main.cpp`。

## `cpp17_attributes`

**特性解析：** 使用 `[[nodiscard]]`、`[[maybe_unused]]`、`[[fallthrough]]` 等标准属性提示编译器。

**关键代码（cpp17_attributes/main.cpp）：**

```cpp
// [[nodiscard]] 告诉调用者：你必须检查返回值！
    [[nodiscard]] bool check_file_exists(const std::string &filename) {
        std::cout << "正在检查文件: " << filename << "..." << std::endl;
        // 假装做了一些检查逻辑
        return false;
    }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 在函数声明上用 [[nodiscard]] 提醒调用方处理结果，给仅在特定配置使用的变量标 [[maybe_unused]]，在 switch 明确贯穿时写 [[fallthrough]]。属性用于表达意图和诊断，不替代正确逻辑。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_attributes
.\build\mingw\bin\cpp17_attributes.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料总结 [[nodiscard]]、[[maybe_unused]]、[[fallthrough]] 对应的返回值提醒、未使用警告和 switch 贯穿标注。

**原始参考：** [原始教程](https://subingwen.cn/cpp/attributes/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_attributes/main.cpp 第 54 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_attributes/main.cpp#L54)。

---

**博客仓库 Markdown：** [查看 cpp17_attributes.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_attributes.md)。
