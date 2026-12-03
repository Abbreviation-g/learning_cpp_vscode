# cpp11_friend

> C++ 标准目录：CPP11；CMake executable target：`cpp11_friend`；源文件：`cpp11_friend/main.cpp`。

## `cpp11_friend`

**特性解析：** 展示 C++11 的友元声明简化，以及通过类型别名声明友元。

**关键代码（cpp11_friend/main.cpp）：**

```cpp
// friend class Tom; // c++98标准语法
        friend Tom; // c++11标准语法
        string name = "jack";
        void print() {
            cout << "my name is " << name << "\n";
        }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 仅在紧密协作的运算符或辅助函数确实需要访问私有状态时声明 friend；C++11 可用别名类型作为友元类型。友元扩大访问面，不应替代合理的公有接口。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_friend
.\build\mingw\bin\cpp11_friend.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：仅在紧密协作的运算符或辅助函数确实需要访问私有状态时声明 friend；C++11 可用别名类型作为友元类型。友元扩大访问面，不应替代合理的公有接口。

**原始参考：** [原始教程](https://subingwen.cn/cpp/friend/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_friend/main.cpp 第 19 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_friend/main.cpp#L19)。

---

**博客仓库 Markdown：** [查看 cpp11_friend.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_friend.md)。
