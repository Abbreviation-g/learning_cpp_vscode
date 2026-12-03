# cpp17_structured_binding

> C++ 标准目录：CPP17；CMake executable target：`cpp17_structured_binding`；源文件：`cpp17_structured_binding/main.cpp`。

## `cpp17_structured_binding`

**特性解析：** 将数组、pair、tuple 或聚合对象拆分绑定到多个具名变量。

**关键代码（cpp17_structured_binding/main.cpp）：**

```cpp
auto &[x2, y2, z2] = arr1; // reference
    std::cout << "x2:" << x2 << ", y2:" << y2 << ", z2:" << z2 << "\n";
    x2 = 5;
    std::cout << "arr1[0]:" << arr1[0] << " (changed, ref)\n";
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 auto [a,b] 解构 pair/tuple/数组或满足条件的聚合对象；需引用原对象时写 auto& 或 const auto&。map 的 key 绑定仍是只读，结构绑定变量不等于复制每个字段。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_structured_binding
.\build\mingw\bin\cpp17_structured_binding.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：用 auto [a,b] 解构 pair/tuple/数组或满足条件的聚合对象；需引用原对象时写 auto& 或 const auto&。map 的 key 绑定仍是只读，结构绑定变量不等于复制每个字段。

**原始参考：** [原始教程](https://subingwen.cn/cpp/structured-bindings/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_structured_binding/main.cpp 第 31 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_structured_binding/main.cpp#L31)。

---

**博客仓库 Markdown：** [查看 cpp17_structured_binding.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_structured_binding.md)。
