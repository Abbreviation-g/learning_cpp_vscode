# cpp11_call_once

> C++ 标准目录：CPP11；CMake executable target：`cpp11_call_once`；源文件：`cpp11_call_once/main.cpp`。

## `cpp11_call_once`

**特性解析：** 用 `std::call_once` 和 `std::once_flag` 保证初始化逻辑只执行一次。

**关键代码（cpp11_call_once/main.cpp）：**

```cpp
static int num = 1;
        call_once(g_flag, do_once, age, name);
        stringstream ss;
        ss << "do_something() function num = " << num++;
        cout << ss.str() << endl;
    }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 让多个线程共享同一个 std::once_flag，并在各自路径调用 std::call_once(flag, init)。只有一个调用会执行初始化函数；若初始化抛异常，后续调用仍可重试，因此初始化状态要由实际操作决定。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_call_once
.\build\mingw\bin\cpp11_call_once.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：让多个线程共享同一个 std::once_flag，并在各自路径调用 std::call_once(flag, init)。只有一个调用会执行初始化函数；若初始化抛异常，后续调用仍可重试，因此初始化状态要由实际操作决定。

**原始参考：** [原始教程](https://subingwen.cn/cpp/call_once/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_call_once/main.cpp 第 26 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_call_once/main.cpp#L26)。

---

**博客仓库 Markdown：** [查看 cpp11_call_once.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_call_once.md)。
