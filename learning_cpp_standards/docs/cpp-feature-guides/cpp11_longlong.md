# cpp11_longlong

> C++ 标准目录：CPP11；CMake executable target：`cpp11_longlong`；源文件：`cpp11_longlong/main.cpp`。

## `cpp11_longlong`

**特性解析：** 使用标准化的 `long long` 整数类型表示更大范围的整数。

**关键代码（cpp11_longlong/main.cpp）：**

```cpp
long long max = LLONG_MAX;
        long long min = LLONG_MIN;
        unsigned long long ull_max = ULLONG_MAX;
        cout << "Max Long Long value: " << max << endl
             << "Min Long Long value: " << min << endl
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 long long / unsigned long long 保存至少 64 位范围的整数，并用 LL/ULL 后缀写大整数常量；跨平台序列化时明确范围和溢出策略，不要把类型宽度当作固定文件布局。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_longlong
.\build\mingw\bin\cpp11_longlong.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 long long / unsigned long long 保存至少 64 位范围的整数，并用 LL/ULL 后缀写大整数常量；跨平台序列化时明确范围和溢出策略，不要把类型宽度当作固定文件布局。

**原始参考：** [原始教程](https://subingwen.cn/cpp/longlong/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_longlong/main.cpp 第 36 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_longlong/main.cpp#L36)。

---

**博客仓库 Markdown：** [查看 cpp11_longlong.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_longlong.md)。
