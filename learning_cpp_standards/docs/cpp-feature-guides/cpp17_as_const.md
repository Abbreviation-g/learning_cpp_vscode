# cpp17_as_const

> C++ 标准目录：CPP17；CMake executable target：`cpp17_as_const`；源文件：`cpp17_as_const/main.cpp`。

## `cpp17_as_const`

**特性解析：** 用 `std::as_const` 将左值转换为 const 引用，便于选择只读重载。

**关键代码（cpp17_as_const/main.cpp）：**

```cpp
T &get_value(size_t index) {
            return const_cast<T &>(std::as_const(*this).get_value(index));
        }

    private:
        std::vector<T> data{ 10, 20, 30 };
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 对左值调用 std::as_const(x) 得到 const 引用，从而选择只读重载或防止循环体修改容器；它不复制对象，也不接受右值，返回引用仍受 x 生命周期约束。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_as_const
.\build\mingw\bin\cpp17_as_const.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料将 std::as_const 定位为左值转 const 引用的工具，能触发只读重载；它不接受右值。

**原始参考：** [原始教程](https://subingwen.cn/cpp/as_const/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_as_const/main.cpp 第 59 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_as_const/main.cpp#L59)。

---

**博客仓库 Markdown：** [查看 cpp17_as_const.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_as_const.md)。
