# cpp20_bit

> C++ 标准目录：CPP20；CMake executable target：`cpp20_bit`；源文件：`cpp20_bit/main.cpp`。

## `cpp20_bit`

**特性解析：** 使用 <bit> 提供的字节序、位表示转换、2 的幂判断/取整、位宽和旋转等通用位操作。

**关键代码（cpp20_bit/main.cpp）：**

```cpp
constexpr float value{ 123.456F };
    uint32_t v1 = std::bit_cast<uint32_t>(value);
    float v2 = std::bit_cast<float>(v1);
    std::cout << std::hex << "v1: " << v1 << ", v2: " << v2 << std::dec << std::endl; // v1: 42f6e979, v2: 123.456

    //   3.std::has_single_bit:检查一个数字是否是2的整数幂
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 std::bit_cast 在大小相同且满足约束的类型间复制对象表示，用 has_single_bit/bit_ceil 处理 2 的幂，用 popcount 计数置位数。位操作通常要求无符号整数，先确认宽度与边界。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_bit
.\build\mingw\bin\cpp20_bit.exe
```

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_bit/main.cpp 第 54 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_bit/main.cpp#L54)。

---

**博客仓库 Markdown：** [查看 cpp20_bit.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_bit.md)。
