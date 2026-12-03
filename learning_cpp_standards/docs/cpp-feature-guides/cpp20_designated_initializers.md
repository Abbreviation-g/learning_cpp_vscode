# cpp20_designated_initializers

> C++ 标准目录：CPP20；CMake executable target：`cpp20_designated_initializers`；源文件：`cpp20_designated_initializers/main.cpp`。

## `cpp20_designated_initializers`

**特性解析：** 按成员名称初始化聚合对象，提升含多个字段对象的初始化可读性。

**语法要点：** C++20 的成员设计器遵循聚合成员声明顺序；它不是 C 语言任意顺序的 designated initializer。

**关键代码（cpp20_designated_initializers/main.cpp）：**

```cpp
int test_designated_initializers() {
    A a{ .x = 1, .z = 2 }; // a.y initialized to 0
    std::cout << "value: " << a.x << "," << a.y << "," << a.z << std::endl;

    A b = { .y{ 1 }, .z{ 2 } }; // b.x initialized to 0
    std::cout << "value: " << b.x << "," << b.y << "," << b.z << std::endl;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 对聚合对象按字段名写 .field = value，便于大型配置对象只初始化关心字段；成员必须按声明顺序排列，不能混入未命名位置初始化，未指定成员走默认初始化。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_designated_initializers
.\build\mingw\bin\cpp20_designated_initializers.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料明确成员指示符须按声明顺序书写，只能指定直接成员，未写字段默认初始化，且不能混合位置初始化。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/140225138)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_designated_initializers/main.cpp 第 49 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_designated_initializers/main.cpp#L49)。

---

**博客仓库 Markdown：** [查看 cpp20_designated_initializers.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_designated_initializers.md)。
