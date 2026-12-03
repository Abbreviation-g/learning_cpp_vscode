# cpp17_ctad

> C++ 标准目录：CPP17；CMake executable target：`cpp17_ctad`；源文件：`cpp17_ctad/main.cpp`。

## `cpp17_ctad`

**特性解析：** 通过类模板参数推导，根据构造参数推断模板类型。

**关键代码（cpp17_ctad/main.cpp）：**

```cpp
void test() {
        MyBox box1(42); // 编译器：参数是 42 → int → 所以 T = int
        MyBox box2(3.14); // 编译器：参数是 3.14 → double → 所以 T = double
        MyBox box3("hello"); // 编译器：参数是 "hello" → const char* → 所以 T = const char*
    }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 构造类模板对象时省略可由构造参数推导的模板实参，例如 std::pair p{1, std::string{"x"}}；当推导结果不符合接口意图时补写显式推导指引或模板参数。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_ctad
.\build\mingw\bin\cpp17_ctad.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料指出 CTAD 一般由构造函数参数推导类型；复杂映射或推导不出来时可提供 deduction guide。

**原始参考：** [原始教程](https://subingwen.cn/cpp/ctad/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_ctad/main.cpp 第 24 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_ctad/main.cpp#L24)。

---

**博客仓库 Markdown：** [查看 cpp17_ctad.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_ctad.md)。
