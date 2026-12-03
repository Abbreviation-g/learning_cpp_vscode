# cpp11_for_range

> C++ 标准目录：CPP11；CMake executable target：`cpp11_for_range`；源文件：`cpp11_for_range/main.cpp`。

## `cpp11_for_range`

**特性解析：** 用范围 `for` 直接遍历容器或其他可迭代对象。

**关键代码（cpp11_for_range/main.cpp）：**

```cpp
cout << "遍历修改之前的容器: ";
        for (auto &value : t) {
            cout << value++ << " ";
        }
        cout << endl << "遍历修改之后的容器: ";
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 只读遍历使用 for (const auto& item : range)，需修改元素时用 auto&，确实要副本时用 auto；遍历 map 时 key 是 const。不要在遍历期间执行会使迭代器失效的容器操作。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_for_range
.\build\mingw\bin\cpp11_for_range.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：只读遍历使用 for (const auto& item : range)，需修改元素时用 auto&，确实要副本时用 auto；遍历 map 时 key 是 const。不要在遍历期间执行会使迭代器失效的容器操作。

**原始参考：** [原始教程](https://subingwen.cn/cpp/for/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_for_range/main.cpp 第 30 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_for_range/main.cpp#L30)。

---

**博客仓库 Markdown：** [查看 cpp11_for_range.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_for_range.md)。
