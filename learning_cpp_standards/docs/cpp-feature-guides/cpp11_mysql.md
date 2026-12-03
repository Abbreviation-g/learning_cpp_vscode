# cpp11_mysql

> 独立 CMake 工程 target，不在根目录的五标准汇总构建中。

# 独立附加 target：cpp11_mysql

**项目解析：** 这是独立于根目录汇总工程的 MySQL C 客户端可执行 target。它连接本机服务、执行 SELECT VERSION() 并读取结果，不是 C++11 语言特性。 它通过 MySQL C 客户端 API 管理连接、执行查询、读取结果并释放资源，构建依赖 MySQL Connector/C 和本机服务。

**关键代码（示意，省略本地连接参数）：**

```cpp
MYSQL *connection = mysql_init(nullptr);
if (mysql_real_connect(connection, host, user, password,
        database, port, nullptr, 0) == nullptr) {
    return 1;
}
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 该 target 是依赖 MySQL Connector/C++ 的数据库客户端演示。先准备 Connector 的头文件、导入库和运行时 DLL，再通过项目配置提供连接参数；连接失败时依次检查服务、库路径和账号配置，不要把真实口令写入源码或博客。

**练习步骤：** 先阅读该 target 的连接初始化代码，准备本机 MySQL 服务和 Connector/C++，再配置本地连接参数并运行；将连接失败、认证失败和 SQL 错误分别处理。

**编译和运行：** 这是独立工程，不属于根目录汇总构建。在工程根目录执行：

```powershell
cd .\cpp11_mysql
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp11_mysql
.\build\mingw\bin\cpp11_mysql.exe
```

默认 Connector 安装路径来自该子工程的 CMake preset；若本机安装位置不同，需调整 CMAKE_INSTALL_PREFIX，并确认 include、lib 与 DLL 齐全。
<!-- codex-expanded-guide:end -->

**源码定位：** [src/main.cpp 第 14 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp11_mysql/src/main.cpp#L14)。此文档只展示 API 调用结构，不复制源码中的本地连接配置。

---

**博客仓库 Markdown：** [查看 cpp11_mysql.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp11_mysql.md)。
