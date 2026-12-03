# cpp17_if_switch

> C++ 标准目录：CPP17；CMake executable target：`cpp17_if_switch`；源文件：`cpp17_if_switch/main.cpp`。

## `cpp17_if_switch`

**特性解析：** 在 `if` 和 `switch` 条件前声明初始化变量，缩小变量作用域。

**关键代码（cpp17_if_switch/main.cpp）：**

```cpp
// C++17: if (init; condition)
    if (auto it = addrs.find("github"); it != addrs.end())
        std::cout << "github: " << it->second << "\n";

    // else 分支中也能使用 init 中声明的变量
    if (auto it = addrs.find("csdn"); it == addrs.end())
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 把查找、解析或资源获取写在 if/switch 的初始化语句中，让结果变量只在判断语句及分支内可见；分支中读取该变量前仍须检查成功状态。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_if_switch
.\build\mingw\bin\cpp17_if_switch.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：把查找、解析或资源获取写在 if/switch 的初始化语句中，让结果变量只在判断语句及分支内可见；分支中读取该变量前仍须检查成功状态。

**原始参考：** [原始教程](https://subingwen.cn/cpp/if-switch/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_if_switch/main.cpp 第 31 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_if_switch/main.cpp#L31)。

---

**博客仓库 Markdown：** [查看 cpp17_if_switch.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_if_switch.md)。
