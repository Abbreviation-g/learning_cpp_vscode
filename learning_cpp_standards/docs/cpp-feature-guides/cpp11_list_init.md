# cpp11_list_init

> C++ 标准目录：CPP11；CMake executable target：`cpp11_list_init`；源文件：`cpp11_list_init/main.cpp`。

## `cpp11_list_init`

**特性解析：** 展示统一的花括号列表初始化及其对窄化转换的限制。

**关键代码（cpp11_list_init/main.cpp）：**

```cpp
Test t3 = { 520 };
        Test t4{ 520 };

        int a1 = { 1314 };
        int a2{ 1314 };
        int arr1[] = { 1, 2, 3 };
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用花括号初始化标量、容器和聚合对象，借助窄化检查减少精度丢失；若构造函数重载中存在 initializer_list，它可能优先匹配。选用花括号前检查目标类型和重载决议。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_list_init
.\build\mingw\bin\cpp11_list_init.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用花括号初始化标量、容器和聚合对象，借助窄化检查减少精度丢失；若构造函数重载中存在 initializer_list，它可能优先匹配。选用花括号前检查目标类型和重载决议。

**原始参考：** [原始教程](https://subingwen.cn/cpp/list-init/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_list_init/main.cpp 第 39 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_list_init/main.cpp#L39)。

---

**博客仓库 Markdown：** [查看 cpp11_list_init.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_list_init.md)。
