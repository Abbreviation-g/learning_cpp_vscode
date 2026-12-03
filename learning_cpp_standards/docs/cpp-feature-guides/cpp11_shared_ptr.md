# cpp11_shared_ptr

> C++ 标准目录：CPP11；CMake executable target：`cpp11_shared_ptr`；源文件：`cpp11_shared_ptr/main.cpp`。

## `cpp11_shared_ptr`

**特性解析：** 用 `std::shared_ptr` 通过共享所有权管理动态对象生命周期。

**关键代码（cpp11_shared_ptr/main.cpp）：**

```cpp
// 使用智能指针管理一块 int 型的堆内存, 内部引用计数为 1
        shared_ptr<int> ptr1 = make_shared<int>(520);
        cout << "ptr1管理的内存引用计数: " << ptr1.use_count() << endl; // 1

        shared_ptr<Test> ptr2 = make_shared<Test>();
        cout << "ptr2管理的内存引用计数: " << ptr2.use_count() << endl;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 std::make_shared<T>(args...) 创建共享对象，把 shared_ptr 按值传给需共同延长生命周期的组件；可用 weak_ptr 表达观察关系并打断所有权环。不要让多个 shared_ptr 从同一裸指针分别构造。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_shared_ptr
.\build\mingw\bin\cpp11_shared_ptr.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 std::make_shared<T>(args...) 创建共享对象，把 shared_ptr 按值传给需共同延长生命周期的组件；可用 weak_ptr 表达观察关系并打断所有权环。不要让多个 shared_ptr 从同一裸指针分别构造。

**原始参考：** [原始教程](https://subingwen.cn/cpp/shared_ptr/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_shared_ptr/main.cpp 第 104 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_shared_ptr/main.cpp#L104)。

---

**博客仓库 Markdown：** [查看 cpp11_shared_ptr.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_shared_ptr.md)。
