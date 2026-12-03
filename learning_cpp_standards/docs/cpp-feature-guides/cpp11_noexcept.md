# cpp11_noexcept

> C++ 标准目录：CPP11；CMake executable target：`cpp11_noexcept`；源文件：`cpp11_noexcept/main.cpp`。

## `cpp11_noexcept`

**特性解析：** 用 `noexcept` 声明函数不抛异常，并查询表达式是否可能抛出。

**阅读提醒：** 同一文件还保留了动态异常说明示例；它与 noexcept 说明不是同一种机制，阅读时应区分。

**关键代码（cpp11_noexcept/main.cpp）：**

```cpp
double divisionMethod(int a, int b) noexcept(true) {
        if (b == 0) {
            cout << "division by zero!!!" << endl;
            return -1;
        }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 对确实不会抛异常的函数标注 noexcept，并用 noexcept(expr) 检查表达式的异常属性；移动操作及析构需遵守其异常约定。异常逃出 noexcept 函数会调用 std::terminate。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_noexcept
.\build\mingw\bin\cpp11_noexcept.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：对确实不会抛异常的函数标注 noexcept，并用 noexcept(expr) 检查表达式的异常属性；移动操作及析构需遵守其异常约定。异常逃出 noexcept 函数会调用 std::terminate。

**原始参考：** [原始教程](https://subingwen.cn/cpp/noexcept/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_noexcept/main.cpp 第 76 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_noexcept/main.cpp#L76)。

---

**博客仓库 Markdown：** [查看 cpp11_noexcept.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_noexcept.md)。
