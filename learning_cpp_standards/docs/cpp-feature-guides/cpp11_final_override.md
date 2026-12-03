# cpp11_final_override

> C++ 标准目录：CPP11；CMake executable target：`cpp11_final_override`；源文件：`cpp11_final_override/main.cpp`。

## `cpp11_final_override`

**特性解析：** 用 `override` 校验虚函数覆写，用 `final` 禁止继续覆写或派生。

**关键代码（cpp11_final_override/main.cpp）：**

```cpp
public:
        void test() override {
            std::cout << "class Child test();" << std::endl;
        }
    };
    void test() {
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 派生类覆写函数后加 override，让签名不匹配在编译期报错；对不应再被重写的虚函数加 final，或对不允许继承的类加 final。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_final_override
.\build\mingw\bin\cpp11_final_override.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：派生类覆写函数后加 override，让签名不匹配在编译期报错；对不应再被重写的虚函数加 final，或对不允许继承的类加 final。

**原始参考：** [原始教程](https://subingwen.cn/cpp/final/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_final_override/main.cpp 第 54 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_final_override/main.cpp#L54)。

---

**博客仓库 Markdown：** [查看 cpp11_final_override.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_final_override.md)。
