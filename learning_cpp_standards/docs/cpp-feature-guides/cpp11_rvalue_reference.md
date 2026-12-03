# cpp11_rvalue_reference

> C++ 标准目录：CPP11；CMake executable target：`cpp11_rvalue_reference`；源文件：`cpp11_rvalue_reference/main.cpp`。

## `cpp11_rvalue_reference`

**特性解析：** 区分左值与右值，并通过右值引用编写可接收临时对象的接口。

**关键代码（cpp11_rvalue_reference/main.cpp）：**

```cpp
// 移动构造(复用另外一个对象里的资源(堆内存)) , m_num 浅拷贝
        Test(Test &&a) : m_num(a.m_num) {
            // a对象的指针指向空
            a.m_num = nullptr;
            std::cout << "move constructor Test(Test&& a): m_num(a.m_num)" << "\n";
        }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 为接收临时对象或转移资源的接口声明 T&& 参数，使用 std::move 把对象交给移动构造/赋值；若在模板 T&& 中转发实参，需结合类型推导与引用折叠判断它是否为 forwarding reference。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_rvalue_reference
.\build\mingw\bin\cpp11_rvalue_reference.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：为接收临时对象或转移资源的接口声明 T&& 参数，使用 std::move 把对象交给移动构造/赋值；若在模板 T&& 中转发实参，需结合类型推导与引用折叠判断它是否为 forwarding reference。

**原始参考：** [原始教程](https://subingwen.cn/cpp/rvalue-reference/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_rvalue_reference/main.cpp 第 59 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_rvalue_reference/main.cpp#L59)。

---

**博客仓库 Markdown：** [查看 cpp11_rvalue_reference.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_rvalue_reference.md)。
