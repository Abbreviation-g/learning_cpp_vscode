# cpp17_filesystem1

> C++ 标准目录：CPP17；CMake executable target：`cpp17_filesystem1`；源文件：`cpp17_filesystem1/main.cpp`。

## `cpp17_filesystem1`

**特性解析：** 使用 `std::filesystem::path` 处理路径，并查询文件状态和属性。

**关键代码（cpp17_filesystem1/main.cpp）：**

```cpp
// 自动添加分隔符
        fs::path full = base / dir / file;
        std::cout << full << std::endl; // "/user/local/data.txt"

        fs::path base1 = "/user/";
        fs::path dir1 = "/local";
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 用 std::filesystem::path 组合路径，用 exists、status、is_regular_file 等查询属性；path 只是路径值，不保证目标存在。对符号链接区分 status 与 symlink_status。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_filesystem1
.\build\mingw\bin\cpp17_filesystem1.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料介绍 path 的跨平台组合与 file_status 查询，并提醒 path 本身只保存路径表达，不保证文件存在。

**原始参考：** [原始教程](https://subingwen.cn/cpp/filesystem1)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_filesystem1/main.cpp 第 33 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_filesystem1/main.cpp#L33)。

---

**博客仓库 Markdown：** [查看 cpp17_filesystem1.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_filesystem1.md)。
