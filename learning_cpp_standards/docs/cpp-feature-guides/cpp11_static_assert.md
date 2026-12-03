# cpp11_static_assert

> C++ 标准目录：CPP11；CMake executable target：`cpp11_static_assert`；源文件：`cpp11_static_assert/main.cpp`。

## `cpp11_static_assert`

**特性解析：** 用 `static_assert` 在编译期检查类型、常量或模板约束。

**阅读提醒：** 当前断言固定要求 sizeof(long) == 4，适合 Windows/LLP64 环境；在 long 为 8 字节的 LP64 平台会在编译期失败，不能把这个平台假设当作 C++11 通用规则。

**关键代码（cpp11_static_assert/main.cpp）：**

```cpp
static_assert(sizeof(long) == 4, "long != 4 bytes");        
    }
} // namespace static_assert_ns
int main() {
    assert_ns::test();
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 把类型性质、数组长度或编译期参数不变量写成 static_assert(condition, message)，让错误在编译时暴露；条件必须是常量表达式，运行时数据应使用普通断言或错误处理。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_static_assert
.\build\mingw\bin\cpp11_static_assert.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：把类型性质、数组长度或编译期参数不变量写成 static_assert(condition, message)，让错误在编译时暴露；条件必须是常量表达式，运行时数据应使用普通断言或错误处理。

**原始参考：** [原始教程](https://subingwen.cn/cpp/static_assert/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp11_static_assert/main.cpp 第 32 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11/cpp11_static_assert/main.cpp#L32)。

---

**博客仓库 Markdown：** [查看 cpp11_static_assert.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_static_assert.md)。
