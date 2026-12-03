# cpp11_union

> C++ 标准目录：CPP11；CMake executable target：`cpp11_union`；源文件：`cpp11_union/main.cpp`。

## `cpp11_union`

**特性解析：** 演示放宽后的联合体成员规则，以及含非平凡成员时的生命周期管理。

**关键代码（cpp11_union/main.cpp）：**

```cpp
namespace union_ns2 {
    union Test {
        int age;
        long id;
        // int& tmp = age; // error非受限联合体中不允许出现引用类型
        static char c;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 把 union 用于确实需要复用存储空间的场景，并显式记录当前活动成员；含 string 等非平凡类型时必须手动构造、切换和析构活动成员。普通业务数据优先考虑 variant。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_union
.\build\mingw\bin\cpp11_union.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：把 union 用于确实需要复用存储空间的场景，并显式记录当前活动成员；含 string 等非平凡类型时必须手动构造、切换和析构活动成员。普通业务数据优先考虑 variant。

**原始参考：** [原始教程](https://subingwen.cn/cpp/union/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_union/main.cpp 第 35 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_union/main.cpp#L35)。

---

**博客仓库 Markdown：** [查看 cpp11_union.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_union.md)。
