# cpp11_bind

> C++ 标准目录：CPP11；CMake executable target：`cpp11_bind`；源文件：`cpp11_bind/main.cpp`。

## `cpp11_bind`

**特性解析：** 使用 `std::function`、`std::bind` 和占位符封装或绑定可调用对象。

**关键代码（cpp11_bind/main.cpp）：**

```cpp
for (int i = 0; i < 10; i++) {
            auto f = std::bind(output_add, i + 100, i + 200);
            call_func(i, i, f);
            function<void(int, int)> f2 = std::bind(output_add, std::placeholders::_1, std::placeholders::_2);
            call_func(i, i, f2);
            // call_func(i, i, output_add);
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 std::bind(callable, 固定参数..., std::placeholders::_1) 预先绑定参数，再将可调用对象交给算法或 std::function；绑定成员函数时还要提供对象或指针。简单转发场景直接写 lambda 通常更易读。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_bind
.\build\mingw\bin\cpp11_bind.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 std::bind(callable, 固定参数..., std::placeholders::_1) 预先绑定参数，再将可调用对象交给算法或 std::function；绑定成员函数时还要提供对象或指针。简单转发场景直接写 lambda 通常更易读。

**原始参考：** [原始教程](https://subingwen.cn/cpp/bind/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_bind/main.cpp 第 236 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_bind/main.cpp#L236)。

---

**博客仓库 Markdown：** [查看 cpp11_bind.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_bind.md)。
