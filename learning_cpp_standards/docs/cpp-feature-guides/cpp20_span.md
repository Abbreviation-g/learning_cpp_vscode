# cpp20_span

> C++ 标准目录：CPP20；CMake executable target：`cpp20_span`；源文件：`cpp20_span/main.cpp`。

## `cpp20_span`

**特性解析：** 用 `std::span` 将连续内存表示为非拥有视图，传递数组区间而无需复制。

**生命周期要点：** span 只保存连续区间的指针与长度，不延长底层数组或容器的生命周期。

**关键代码（cpp20_span/main.cpp）：**

```cpp
int a[]{ 8, 7, 6 };
    std::span<int> sp1(a);
    std::cout << sp1.front() << "," << sp1.back() << "," << sp1[1] << "," << *sp1.data() << std::endl; // 8,6,7,8

    auto print = [](auto sp) {
        for (auto v : sp)
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 std::span<T> 接收数组、vector 或连续区间，把 data 与 size 一起传给不拥有数据的函数；被引用内存必须活到 span 使用结束，容器扩容或销毁后视图失效。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_span
.\build\mingw\bin\cpp20_span.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料将 span 作为连续对象序列的非拥有视图，展示静态/动态 extent 与 first/last/subspan 操作。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/143082300)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_span/main.cpp 第 18 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_span/main.cpp#L18)。

---

**博客仓库 Markdown：** [查看 cpp20_span.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_span.md)。
