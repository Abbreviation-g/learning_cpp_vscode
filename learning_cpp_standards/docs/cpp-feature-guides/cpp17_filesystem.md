# cpp17_filesystem

> C++ 标准目录：CPP17；CMake executable target：`cpp17_filesystem`；源文件：`cpp17_filesystem/main.cpp`。

## `cpp17_filesystem`

**特性解析：** 使用 `std::filesystem` 创建、遍历、复制、重命名或删除文件与目录。

**关键代码（cpp17_filesystem/main.cpp）：**

```cpp
fs::path p = fs::path{ "a/b/c" };
        bool created = fs::create_directories(p);
        if (created) {
            std::cout << "创建成功" << std::endl;
            bool removed = fs::remove_all(p);
            std::cout << (removed ? "删除成功" : "删除失败") << "\n";
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 使用 filesystem::path 表示路径，再调用 create_directories、copy、rename、remove 和 directory_iterator 管理文件；用 error_code 重载处理可预期的文件系统失败，注意删除操作具有破坏性。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_filesystem
.\build\mingw\bin\cpp17_filesystem.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：参考资料覆盖目录创建、复制、重命名、删除和遍历，建议针对预期错误使用 error_code 版本避免异常控制流程。

**原始参考：** [原始教程](https://subingwen.cn/cpp/filesystem2/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_filesystem/main.cpp 第 51 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_filesystem/main.cpp#L51)。

---

**博客仓库 Markdown：** [查看 cpp17_filesystem.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_filesystem.md)。
