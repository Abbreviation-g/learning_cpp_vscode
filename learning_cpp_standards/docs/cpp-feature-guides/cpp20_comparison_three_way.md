# cpp20_comparison_three_way

> C++ 标准目录：CPP20；CMake executable target：`cpp20_comparison_three_way`；源文件：`cpp20_comparison_three_way/main.cpp`。

## `cpp20_comparison_three_way`

**特性解析：** 使用 `<=>` 三向比较运算符，并通过默认比较生成相关关系比较。

**关键代码（cpp20_comparison_three_way/main.cpp）：**

```cpp
void compare(T x, T y) {
        auto ret = x <=> y;
        std::cout << "name: " << typeid(ret).name() << "\n";
        if (ret < 0) {
            std::cout << "x < y:" << x << "," << y << std::endl;
        } else if (ret == 0) {
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 给类型定义 auto operator<=>(const T&) const = default，让成员按声明顺序参与比较并生成相应关系比较；自定义比较时明确比较字段优先级并保证返回 ordering 类型一致。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_comparison_three_way
.\build\mingw\bin\cpp20_comparison_three_way.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：参考强调 <=> 可统合相等与顺序比较，自定义类型可默认比较成员，ordering 类别决定比较语义。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/140078283)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_comparison_three_way/main.cpp 第 25 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_comparison_three_way/main.cpp#L25)。

---

**博客仓库 Markdown：** [查看 cpp20_comparison_three_way.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_comparison_three_way.md)。
