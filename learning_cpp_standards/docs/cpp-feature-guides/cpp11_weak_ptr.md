# cpp11_weak_ptr

> C++ 标准目录：CPP11；CMake executable target：`cpp11_weak_ptr`；源文件：`cpp11_weak_ptr/main.cpp`。

## `cpp11_weak_ptr`

**特性解析：** 用 `std::weak_ptr` 观察共享对象而不延长其生命周期，避免循环引用。

**关键代码（cpp11_weak_ptr/main.cpp）：**

```cpp
std::weak_ptr<int> wp2{ wp1 };
        std::weak_ptr<int> wp3{ sp };
        std::weak_ptr<int> wp4;
        wp4 = sp;
        std::weak_ptr<int> wp5;
        wp5 = wp3;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 从 shared_ptr 构造 weak_ptr 观察对象，通过 lock() 得到临时 shared_ptr 后再访问；不要只调用 expired() 后假设对象仍然存在。用它打破双向 shared_ptr 形成的循环引用。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_weak_ptr
.\build\mingw\bin\cpp11_weak_ptr.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：从 shared_ptr 构造 weak_ptr 观察对象，通过 lock() 得到临时 shared_ptr 后再访问；不要只调用 expired() 后假设对象仍然存在。用它打破双向 shared_ptr 形成的循环引用。

**原始参考：** [原始教程](https://subingwen.cn/cpp/weak_ptr/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_weak_ptr/main.cpp 第 43 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_weak_ptr/main.cpp#L43)。

---

**博客仓库 Markdown：** [查看 cpp11_weak_ptr.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_weak_ptr.md)。
