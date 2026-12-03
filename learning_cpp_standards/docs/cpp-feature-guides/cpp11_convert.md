# cpp11_convert

> C++ 标准目录：CPP11；CMake executable target：`cpp11_convert`；源文件：`cpp11_convert/main.cpp`。

## `cpp11_convert`

**特性解析：** 使用标准库函数在数值与字符串之间转换。

**关键代码（cpp11_convert/main.cpp）：**

```cpp
int myint1 = std::stoi(str1);
    float myint2 = std::stof(str2);
    int myint3 = std::stoi(str3);
    // 错误： 'std::invalid_argument'
    // int myint4 = std::stoi(str4);
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 std::to_string 做数值到字符串的常见转换，用 stoi/stol/stof 等处理反向转换；传入 pos 检查实际消费字符数，按协议需要时拒绝尾随字符。转换失败会抛 invalid_argument 或 out_of_range。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_convert
.\build\mingw\bin\cpp11_convert.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 std::to_string 做数值到字符串的常见转换，用 stoi/stol/stof 等处理反向转换；传入 pos 检查实际消费字符数，按协议需要时拒绝尾随字符。转换失败会抛 invalid_argument 或 out_of_range。

**原始参考：** [原始教程](https://subingwen.cn/cpp/convert/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_convert/main.cpp 第 30 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_convert/main.cpp#L30)。

---

**博客仓库 Markdown：** [查看 cpp11_convert.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_convert.md)。
