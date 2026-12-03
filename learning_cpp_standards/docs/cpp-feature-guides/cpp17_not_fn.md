# cpp17_not_fn

> C++ 标准目录：CPP17；CMake executable target：`cpp17_not_fn`；源文件：`cpp17_not_fn/main.cpp`。

## `cpp17_not_fn`

**特性解析：** 用 `std::not_fn` 包装可调用对象并反转其布尔结果。

**关键代码（cpp17_not_fn/main.cpp）：**

```cpp
// 使用 std::not_fn 包装它，变为 "大于等于 20"
        auto new_end = std::remove_if(nums.begin(), nums.end(), std::not_fn(is_less_than_20));
        print_v(nums);
        nums.erase(new_end, nums.end());
        // 输出: 5 10 15 1 2
        print_v(nums);
```

<!-- codex-expanded-guide:start -->

## 使用方法

**实际用法：** 将谓词传给 std::not_fn(predicate) 得到结果取反的可调用包装器，再传给 find_if 等接受谓词的算法；它不负责绑定成员函数所需对象。

**练习步骤：** 先运行本 target 的关键代码，观察输出或状态；再把示例输入、类型或数据结构替换为自己的场景，并按上文说明检查生命周期、错误状态和边界值。

**编译和运行：** 在工程根目录执行以下命令，单独构建并运行此 target：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild --target cpp17_not_fn
.\build\mingw\bin\cpp17_not_fn.exe
```

## 源码参考链接要点

以下为源码注释所列资料的摘要转述，保留原链接供核对：资料说明 not_fn 只反转调用结果，不会绑定成员函数所需的对象参数。

**原始参考：** [原始教程](https://subingwen.cn/cpp/not_fn/)

<!-- codex-expanded-guide:end -->

**源码定位：** [cpp17_not_fn/main.cpp 第 36 行附近](https://github.com/Abbreviation-g/learning_cpp_vscode/blob/main/learning_cpp_standards/cpp17/cpp17_not_fn/main.cpp#L36)。

---

**博客仓库 Markdown：** [查看 cpp17_not_fn.md](https://github.com/Abbreviation-g/Abbreviation-g.github.io/blob/main/articles/cpp-feature-guides/cpp17_not_fn.md)。
