# cpp17_any

> C++ 标准目录：CPP17；CMake executable target：`cpp17_any`；源文件：`cpp17_any/main.cpp`。

## `cpp17_any`

**特性解析：** 用 `std::any` 存放任意可拷贝类型，并在读取时检查实际类型。

**关键代码（cpp17_any/main.cpp）：**

```cpp
// 2. 直接存储各种类型
        std::any a2 = 11;
        std::any a3 = 2.22;
        std::any a4 = std::string("xxx");
        std::any a5 = "c-string"; // const char*
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 std::any 保存需要运行时变化的可拷贝类型，读取前先用 any_cast<T> 或指针式 any_cast 检查当前类型；若候选类型固定，优先考虑 variant 获得穷尽访问检查。存入的类型必须可拷贝构造。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_any
.\build\mingw\bin\cpp17_any.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：参考资料把 std::any 定义为可保存任意可拷贝构造类型的类型安全容器；取值时先检查实际类型，再用 any_cast 访问。

**原始参考：** [原始教程](https://subingwen.cn/cpp/any/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_any/main.cpp 第 20 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_any/main.cpp#L20)。

---

**博客仓库 Markdown：** [查看 cpp17_any.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_any.md)。
