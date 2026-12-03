# cpp20_syncstream

> C++ 标准目录：CPP20；CMake executable target：`cpp20_syncstream`；源文件：`cpp20_syncstream/main.cpp`。

## `cpp20_syncstream`

**特性解析：** 用 `std::osyncstream` 缓冲并同步多线程输出，减少交错文本。

**关键代码（cpp20_syncstream/main.cpp）：**

```cpp
void func1(int id, std::ostream &sync_out) {
        std::osyncstream sync_stream(sync_out);
        sync_stream << "thread " << id << " is running" << std::endl;
    }

    void func2(int id, std::ostream &out) {
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 每个线程为共享输出流创建独立 std::osyncstream，先写完整条消息再析构或 emit，保证缓冲内容以连续片段传送；它同步字符序列，不会替你同步其他共享状态。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp20_syncstream
.\build\mingw\bin\cpp20_syncstream.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料说明 osyncstream 先在各自缓冲区累积字符，再整体提交到共享输出流，避免多线程输出内容互相穿插。

**原始参考：** [CSDN 参考文章](https://blog.csdn.net/fengbingchun/article/details/143082575)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp20_syncstream/main.cpp 第 18 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp20/cpp20_syncstream/main.cpp#L18)。

---

**博客仓库 Markdown：** [查看 cpp20_syncstream.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp20_syncstream.md)。
