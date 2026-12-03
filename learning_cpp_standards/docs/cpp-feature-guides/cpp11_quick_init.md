# cpp11_quick_init

> C++ 标准目录：CPP11；CMake executable target：`cpp11_quick_init`；源文件：`cpp11_quick_init/main.cpp`。

## `cpp11_quick_init`

**特性解析：** 在类成员声明处提供默认初始化值，减少构造函数重复赋值。

**关键代码（cpp11_quick_init/main.cpp）：**

```cpp
private:
        int a = 9;
        int b = { 5 };
        int c{ 12 };
        double array[4] = { 3.14, 3.15, 3.16, 3.17 };
        double array1[4]{ 3.14, 3.15, 3.16, 3.17 };
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 在成员声明处写默认成员初始化值，让常见构造路径自动获得合理状态；某个构造函数的成员初始化列表可覆盖默认值。依赖其他成员的初始化时注意按声明顺序执行。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_quick_init
.\build\mingw\bin\cpp11_quick_init.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：在成员声明处写默认成员初始化值，让常见构造路径自动获得合理状态；某个构造函数的成员初始化列表可覆盖默认值。依赖其他成员的初始化时注意按声明顺序执行。

**原始参考：** [原始教程](https://subingwen.cn/cpp/quick_init/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_quick_init/main.cpp 第 35 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_quick_init/main.cpp#L35)。

---

**博客仓库 Markdown：** [查看 cpp11_quick_init.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_quick_init.md)。
