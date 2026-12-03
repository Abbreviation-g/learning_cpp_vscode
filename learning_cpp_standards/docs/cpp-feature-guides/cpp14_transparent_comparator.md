# cpp14_transparent_comparator

> C++ 标准目录：CPP14；CMake executable target：`cpp14_transparent_comparator`；源文件：`cpp14_transparent_comparator/main.cpp`。

## `cpp14_transparent_comparator`

**特性解析：** 使用透明比较器对关联容器进行异构查找，避免为查找键构造临时对象。

**关键代码（cpp14_transparent_comparator/main.cpp）：**

```cpp
std::set<std::string, std::less<std::string>> s1{ "hello", "world" };
        std::set<std::string, std::less<>> s2{ "hello", "world" }; // 使用透明版本

        auto it1 = s1.find("hello"); // 隐式类型转换得到一个临时string对象
        auto it2 = s2.find("world"); // 透明版本可以接收const char*类型
        std::cout << "it1: " << *it1 << std::endl;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 将 map/set 的比较器设为 std::less<> 等透明比较器，再用 string_view 或 const char* 调用 find/contains，避免先构造 key_type 临时对象。异构查找类型必须能和 key 做一致比较。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp14_transparent_comparator
.\build\mingw\bin\cpp14_transparent_comparator.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：将 map/set 的比较器设为 std::less<> 等透明比较器，再用 string_view 或 const char* 调用 find/contains，避免先构造 key_type 临时对象。异构查找类型必须能和 key 做一致比较。

**原始参考：** [原始教程](https://subingwen.cn/cpp/transparent-comparator/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp14_transparent_comparator/main.cpp 第 124 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp14/cpp14_transparent_comparator/main.cpp#L124)。

---

**博客仓库 Markdown：** [查看 cpp14_transparent_comparator.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp14_transparent_comparator.md)。
