# cpp17_enum_init

> C++ 标准目录：CPP17；CMake executable target：`cpp17_enum_init`；源文件：`cpp17_enum_init/main.cpp`。

## `cpp17_enum_init`

**特性解析：** 使用直接列表初始化创建作用域枚举值，并检查底层类型转换。

**关键代码（cpp17_enum_init/main.cpp）：**

```cpp
// 新做法 C++17：
        Status s1{ 51 }; // ✅ 完美！直接用大括号赋予一个未定义的值
        Status s2 = { Status::OK }; // ✅ 当然也可以用已有的枚举值
        Status s3{ 255 }; // ✅ 只要不超过 unsigned char (0-255) 的范围

        std::cout << "Status s1 的原始值: " << static_cast<int>(s1) << std::endl;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 当底层整数类型已知且数值在其范围内时，用 enum class E{value} 做直接列表初始化；花括号保留窄化检查。外部数据仍应验证取值是否属于业务枚举成员。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_enum_init
.\build\mingw\bin\cpp17_enum_init.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料介绍 C++17 允许 enum class 直接花括号初始化整数，只要该值可由枚举底层类型表示。

**原始参考：** [原始教程](https://subingwen.cn/cpp/enum-init/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_enum_init/main.cpp 第 31 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_enum_init/main.cpp#L31)。

---

**博客仓库 Markdown：** [查看 cpp17_enum_init.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_enum_init.md)。
