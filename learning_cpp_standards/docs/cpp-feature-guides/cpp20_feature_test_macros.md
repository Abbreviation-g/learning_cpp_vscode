# cpp20_feature_test_macros

> C++ 标准目录：CPP20；CMake executable target：`cpp20_feature_test_macros`；源文件：`cpp20_feature_test_macros/main.cpp`。

## `cpp20_feature_test_macros`

**特性解析：** 检查语言及标准库 feature-test 宏，以判断编译器实现了哪些功能。

**关键代码（cpp20_feature_test_macros/main.cpp）：**

```cpp
#ifdef __cpp_consteval
    std::cout << "support consteval" << std::endl;
#else
    std::cout << "Warning: unsupport consteval" << std::endl;
#endif
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 先包含 <version> 或所需库头文件，再用 #ifdef 或比较 __cpp_lib_* / __cpp_* 的数值宏判断实现能力；宏值可区分特性版本，不能仅凭语言模式就假设库组件可用。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_feature_test_macros
.\build\mingw\bin\cpp20_feature_test_macros.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：CSDN 资料解释语言宏、库宏和 <version> 的作用；cppreference 清单提供宏名及特性值用于实现能力检测。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/139896405)、[cppreference 参考](https://en.cppreference.com/w/cpp/feature_test)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_feature_test_macros/main.cpp 第 29 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_feature_test_macros/main.cpp#L29)。

---

**博客仓库 Markdown：** [查看 cpp20_feature_test_macros.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_feature_test_macros.md)。
