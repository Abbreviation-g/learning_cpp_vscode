# cpp23_import

> C++ 标准目录：CPP23；CMake executable target：`cpp23_import`；源文件：`cpp23_import/main.cpp`。

## `cpp23_import`

**特性解析：** 使用 `import std;` 导入标准库模块，展示 C++23 标准库模块的基本写法。

**工具链提醒：** import std 需要编译器、标准库模块和预先生成的模块缓存匹配；构建步骤见工程 README 的 C++23 import std 小节。

**关键代码（cpp23_import/main.cpp）：**

```cpp
import std;

// cd build/mingw
// g++ -std=c++23 -fmodules-ts -fsearch-include-path -c bits/std.cc
// g++ -std=c++23 -fmodules-ts main.cpp
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 在支持标准库模块的 C++23 工具链中用 import std; 引入标准库模块；需由编译器与构建系统先生成/发现模块接口，单纯设置 -std=c++23 不一定足够。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp23_import
.\build\mingw\bin\cpp23_import.exe
```

import std; 对编译器、CMake 和标准库模块接口均有要求，工具链尚未提供模块构建支持时，这条 target 可能无法构建。
<!-- codex-expanded-guide:end -->

**源码定位：** [cpp23_import/main.cpp 第 1 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp23/cpp23_import/main.cpp#L1)。

---

**博客仓库 Markdown：** [查看 cpp23_import.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp23_import.md)。
