# cpp17_search

> C++ 标准目录：CPP17；CMake executable target：`cpp17_search`；源文件：`cpp17_search/main.cpp`。

## `cpp17_search`

**特性解析：** 将搜索算法作为搜索器传给 `std::search`，演示默认、Boyer–Moore 等搜索方式。

**关键代码（cpp17_search/main.cpp）：**

```cpp
// 2. 创建搜索器
        std::boyer_moore_searcher searcher(needle.begin(), needle.end());

        // 3. 执行搜索
        auto it = std::search(hay.begin(), hay.end(), searcher);
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 构造 std::boyer_moore_searcher(pattern.begin(), pattern.end()) 并传给 std::search 的搜索器重载，以复用模式进行多次查找；模式迭代器与搜索文本迭代器需满足算法要求。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_search
.\build\mingw\bin\cpp17_search.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料说明 C++17 为 std::search 增加 searcher 参数，可用默认或 Boyer–Moore 等策略重复搜索模式。

**原始参考：** [原始教程](https://subingwen.cn/cpp/search/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_search/main.cpp 第 73 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_search/main.cpp#L73)。

---

**博客仓库 Markdown：** [查看 cpp17_search.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_search.md)。
