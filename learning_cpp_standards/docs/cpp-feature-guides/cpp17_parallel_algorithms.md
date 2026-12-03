# cpp17_parallel_algorithms

> C++ 标准目录：CPP17；CMake executable target：`cpp17_parallel_algorithms`；源文件：`cpp17_parallel_algorithms/main.cpp`。

## `cpp17_parallel_algorithms`

**特性解析：** 使用执行策略调用标准算法，比较顺序、并行或向量化执行方式。

**并行要点：** execution policy 表达调用方选择的执行策略；是否实际并行以及性能收益仍取决于实现、算法和输入规模。

**关键代码（cpp17_parallel_algorithms/main.cpp）：**

```cpp
auto start = std::chrono::steady_clock::now();
        std::sort(std::execution::par, v.begin(), v.end());
        auto end = std::chrono::steady_clock::now();
        auto elapsed_sec = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        std::cout << "std::sort execution time: " << elapsed_sec.count() << " microseconds\n";
    }
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 在 sort、for_each、reduce 等算法中传 std::execution::par 等执行策略，确保回调无数据竞争且允许算法重排执行；小数据或高开销任务未必更快，并行后端支持依实现和工具链。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_parallel_algorithms
.\build\mingw\bin\cpp17_parallel_algorithms.exe
```

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_parallel_algorithms/main.cpp 第 34 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_parallel_algorithms/main.cpp#L34)。

---

**博客仓库 Markdown：** [查看 cpp17_parallel_algorithms.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_parallel_algorithms.md)。
