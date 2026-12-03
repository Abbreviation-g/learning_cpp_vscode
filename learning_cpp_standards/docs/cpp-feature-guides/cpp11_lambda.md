# cpp11_lambda

> C++ 标准目录：CPP11；CMake executable target：`cpp11_lambda`；源文件：`cpp11_lambda/main.cpp`。

## `cpp11_lambda`

**特性解析：** 用 lambda 表达式就地定义可捕获局部变量的匿名可调用对象。

**关键代码（cpp11_lambda/main.cpp）：**

```cpp
};
            auto x3 = [&] {
                return m_number + x + y;
            };
            auto x4 = [this] {
                return m_number;
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 按捕获列表、参数和函数体定义局部可调用对象；引用捕获适合同步短生命周期调用，值捕获复制外部值，必要时用 mutable 修改闭包副本。异步保存闭包时先确认引用对象仍存活。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_lambda
.\build\mingw\bin\cpp11_lambda.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：按捕获列表、参数和函数体定义局部可调用对象；引用捕获适合同步短生命周期调用，值捕获复制外部值，必要时用 mutable 修改闭包副本。异步保存闭包时先确认引用对象仍存活。

**原始参考：** [原始教程](https://subingwen.cn/cpp/lambda/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_lambda/main.cpp 第 47 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_lambda/main.cpp#L47)。

---

**博客仓库 Markdown：** [查看 cpp11_lambda.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_lambda.md)。
