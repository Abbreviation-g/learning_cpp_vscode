# cpp17_smart_pointer

> C++ 标准目录：CPP17；CMake executable target：`cpp17_smart_pointer`；源文件：`cpp17_smart_pointer/main.cpp`。

## `cpp17_smart_pointer`

**特性解析：** 演示智能指针数组特化等增强，例如 `shared_ptr<T[]>` 的索引和自动释放。

**关键代码（cpp17_smart_pointer/main.cpp）：**

```cpp
constexpr int len = 5;
        std::shared_ptr<int[]> arr{ new int[len]{} };
        // 赋值：现在编译器能找到 operator[] 了
        for (int i = 0; i < len; i++) {
            arr[i] = i * 10;
        }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 需要共享管理动态数组时使用 shared_ptr<T[]> 并用 p[i] 访问，借助数组删除器自动释放；普通数组若无需共享所有权，优先 unique_ptr<T[]> 或容器。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_smart_pointer
.\build\mingw\bin\cpp17_smart_pointer.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：需要共享管理动态数组时使用 shared_ptr<T[]> 并用 p[i] 访问，借助数组删除器自动释放；普通数组若无需共享所有权，优先 unique_ptr<T[]> 或容器。

**原始参考：** [原始教程](https://subingwen.cn/cpp/smart_pointer/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_smart_pointer/main.cpp 第 16 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_smart_pointer/main.cpp#L16)。

---

**博客仓库 Markdown：** [查看 cpp17_smart_pointer.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_smart_pointer.md)。
