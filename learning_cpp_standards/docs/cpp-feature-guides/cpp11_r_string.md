# cpp11_r_string

> C++ 标准目录：CPP11；CMake executable target：`cpp11_r_string`；源文件：`cpp11_r_string/main.cpp`。

## `cpp11_r_string`

**特性解析：** 使用原始字符串字面量，减少正则表达式、路径和多行文本中的转义。

**关键代码（cpp11_r_string/main.cpp）：**

```cpp
cout << str1 << endl;
        string str2 = R"(D:\hello\world\test.text)";
        cout << str2 << endl;
        string str3 = R"(a 
        b
        c
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 将含反斜杠、引号或多行内容的文本写成原始字符串字面量，用于路径、正则和嵌入文本；当正文含默认结束符序列时自定义分隔符。原始字符串仍保留正文字符，不执行普通转义。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_r_string
.\build\mingw\bin\cpp11_r_string.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：将含反斜杠、引号或多行内容的文本写成原始字符串字面量，用于路径、正则和嵌入文本；当正文含默认结束符序列时自定义分隔符。原始字符串仍保留正文字符，不执行普通转义。

**原始参考：** [配套视频](https://www.bilibili.com/video/BV1bX4y1G7ks)、[原始教程](https://subingwen.cn/cpp/R/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_r_string/main.cpp 第 18 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_r_string/main.cpp#L18)。

---

**博客仓库 Markdown：** [查看 cpp11_r_string.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_r_string.md)。
