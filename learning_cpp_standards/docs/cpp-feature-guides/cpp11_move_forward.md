# cpp11_move_forward

> C++ 标准目录：CPP11；CMake executable target：`cpp11_move_forward`；源文件：`cpp11_move_forward/main.cpp`。

## `cpp11_move_forward`

**特性解析：** 用 `std::move` 转换为右值引用、用 `std::forward` 保留转发引用的值类别。

**关键代码（cpp11_move_forward/main.cpp）：**

```cpp
printValue(std::move(v));
        printValue(std::forward<T>(v));
        cout << "\n";
    }
    void test() {
        testForward(520);
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 在已确认可丢弃原值的场景用 std::move(x) 允许调用移动操作；在转发引用模板中用 std::forward<T>(x) 保留实参原值类别。move 只是转换，是否转移资源取决于实际匹配的操作。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_move_forward
.\build\mingw\bin\cpp11_move_forward.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：在已确认可丢弃原值的场景用 std::move(x) 允许调用移动操作；在转发引用模板中用 std::forward<T>(x) 保留实参原值类别。move 只是转换，是否转移资源取决于实际匹配的操作。

**原始参考：** [原始教程](https://subingwen.cn/cpp/move-forward/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_move_forward/main.cpp 第 115 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_move_forward/main.cpp#L115)。

---

**博客仓库 Markdown：** [查看 cpp11_move_forward.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_move_forward.md)。
