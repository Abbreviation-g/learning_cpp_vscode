# cpp17_map_set

> C++ 标准目录：CPP17；CMake executable target：`cpp17_map_set`；源文件：`cpp17_map_set/main.cpp`。

## `cpp17_map_set`

**特性解析：** 演示关联容器节点提取/合并、异构查找和免重复查找的插入接口。

**关键代码（cpp17_map_set/main.cpp）：**

```cpp
std::map<int, std::string> m{ { 1, "Apple" }, { 2, "Banana" } };
        std::map<int, std::string>::node_type map_node = m.extract(1);
        if (!map_node.empty()) {
            std::cout << "Extracted from map: ";
            std::cout << "key: " << map_node.key();
            std::cout << ", value= " << map_node.mapped();
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 新建元素用 try_emplace 避免已存在时构造 mapped value，更新或插入用 insert_or_assign；需要跨容器搬移元素时用 extract/merge 节点句柄。异构查找需透明比较器。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_map_set
.\build\mingw\bin\cpp17_map_set.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料详述 try_emplace 避免键已存在时构造值、insert_or_assign 区分插入与赋值，以及 extract/merge 节点转移。

**原始参考：** [原始教程](https://subingwen.cn/cpp/map_set/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_map_set/main.cpp 第 79 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_map_set/main.cpp#L79)。

---

**博客仓库 Markdown：** [查看 cpp17_map_set.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_map_set.md)。
