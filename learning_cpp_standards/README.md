# C++ 标准特性学习工程

这是一个按 C++ 标准版本组织的示例集合，用来对照学习 C++11、C++14、C++17、C++20 和 C++23 的语言及标准库特性。每个示例通常是独立的可执行程序，可以单独配置、编译、运行和调试。

根目录的 CMake 工程通过 `add_subdirectory` 汇总五个标准子工程，支持一次构建全部示例。`cpp11_mysql` 是额外的 C++11/MySQL 客户端示例，有自己的 CMake 工程，不属于根目录的汇总构建。

## 工程目录

```text
.
├── CMakeLists.txt                       # 汇总 cpp11、cpp14、cpp17、cpp20、cpp23
├── CMakePresets.json                    # 根工程的 MinGW 和 Ninja/Clang 预设
├── learning_cpp_standards.code-workspace # VS Code 多根工作区
├── cpp11/                               # C++11 示例和独立 CMake 工程
├── cpp11_mysql/                         # 独立的 C++11/MySQL 客户端示例
├── cpp14/                               # C++14 示例和独立 CMake 工程
├── cpp17/                               # C++17 示例和独立 CMake 工程
├── cpp20/                               # C++20 示例和独立 CMake 工程
└── cpp23/                               # C++23 示例（含 import std 模块示例）
```

每个 `cppXX` 子工程都包含自己的 `CMakeLists.txt`、`CMakePresets.json` 和 `.vscode/` 配置。多数示例放在以特性命名的目录下，例如 `cpp17/cpp17_structured_binding/main.cpp`；在 `CMakeLists.txt` 中注册的示例对应独立的 CMake executable target。
逐 target 的特性解析、关键代码和源码链接整理在 docs/cpp-feature-guides/ 目录中，共 103 份 Markdown 文档。

## 各标准示例内容

下表概括本仓库当前已有的示例，并非相应标准全部特性的清单。最后一列是对应 CMake 工程中的可执行 target 数量。
五个标准子工程共有 102 个 target；独立 cpp11_mysql 另有 1 个 target，不进入根目录汇总构建。

| 标准 | 主要示例主题 | 示例数 |
| --- | --- | ---: |
| C++11 | auto / decltype、lambda、范围 for、右值引用与移动语义、智能指针、强类型枚举、列表初始化、constexpr、noexcept、引用限定符、线程同步、chrono、自定义字面量等 | 37 |
| C++14 | 泛型 lambda、放宽的 `constexpr`、变量模板、二进制字面量、`auto` 返回类型推导、自定义字面量、透明比较器、`unique_ptr` 改进等 | 10 |
| C++17 | 结构化绑定、带初始化语句的 `if` / `switch`、折叠表达式、`if constexpr`、类模板参数推导、内联变量、`optional` / `variant` / `any`、`string_view`、`filesystem`、`charconv`、并行算法等 | 31 |
| C++20 | concepts、ranges、协程、jthread、span、format、source_location、consteval / constinit、三向比较、指定初始化、缩写函数模板、bit 等 | 21 |
| C++23 | deducing this、import std 标准库模块，以及对象语义演示 | 3 |

## 各标准下每个示例工程的介绍

以下按 CMake target 列出当前工程注册的每个示例。点开 target 名称可以直接查看对应源码；除特别说明外，源码位于同名目录的 `main.cpp` 中。

### C++11（37 个示例）

| 示例工程 | 内容介绍 |
| --- | --- |
| [cpp11_constexpr](cpp11/cpp11_constexpr/main.cpp) | 用 `constexpr` 将满足条件的表达式或函数调用放到编译期求值。 |
| [cpp11_custom_literal](cpp11/cpp11_custom_literal/main.cpp) | 定义用户自定义字面量后缀，为数值或字符串字面量增加领域含义。 |
| [cpp11_nullptr](cpp11/cpp11_nullptr/main.cpp) | 使用 `nullptr` 表示空指针，避免整数 `0` 在重载解析中的歧义。 |
| [cpp11_r_string](cpp11/cpp11_r_string/main.cpp) | 使用原始字符串字面量，减少正则表达式、路径和多行文本中的转义。 |
| [cpp11_auto_decltype](cpp11/cpp11_auto_decltype/main.cpp) | 用 `auto` 推导变量类型、用 `decltype` 查询表达式类型。 |
| [cpp11_final_override](cpp11/cpp11_final_override/main.cpp) | 用 `override` 校验虚函数覆写，用 `final` 禁止继续覆写或派生。 |
| [cpp11_template](cpp11/cpp11_template/main.cpp) | 通过容器遍历等示例介绍泛型模板写法及模板语法改进。 |
| [cpp11_using](cpp11/cpp11_using/main.cpp) | 展示类型别名、别名模板，以及用 `using` 引入基类重载。 |
| [cpp11_constructor](cpp11/cpp11_constructor/main.cpp) | 用委托构造函数复用初始化逻辑，并继承基类构造函数。 |
| [cpp11_list_init](cpp11/cpp11_list_init/main.cpp) | 展示统一的花括号列表初始化及其对窄化转换的限制。 |
| [cpp11_for_range](cpp11/cpp11_for_range/main.cpp) | 用范围 `for` 直接遍历容器或其他可迭代对象。 |
| [cpp11_bind](cpp11/cpp11_bind/main.cpp) | 使用 `std::function`、`std::bind` 和占位符封装或绑定可调用对象。 |
| [cpp11_lambda](cpp11/cpp11_lambda/main.cpp) | 用 lambda 表达式就地定义可捕获局部变量的匿名可调用对象。 |
| [cpp11_rvalue_reference](cpp11/cpp11_rvalue_reference/main.cpp) | 区分左值与右值，并通过右值引用编写可接收临时对象的接口。 |
| [cpp11_move_forward](cpp11/cpp11_move_forward/main.cpp) | 用 `std::move` 转换为右值引用、用 `std::forward` 保留转发引用的值类别。 |
| [cpp11_shared_ptr](cpp11/cpp11_shared_ptr/main.cpp) | 用 `std::shared_ptr` 通过共享所有权管理动态对象生命周期。 |
| [cpp11_unique_ptr](cpp11/cpp11_unique_ptr/main.cpp) | 用 `std::unique_ptr` 表达独占所有权，并通过移动转移资源。 |
| [cpp11_weak_ptr](cpp11/cpp11_weak_ptr/main.cpp) | 用 `std::weak_ptr` 观察共享对象而不延长其生命周期，避免循环引用。 |
| [cpp11_enum](cpp11/cpp11_enum/main.cpp) | 使用 `enum class` 定义作用域受限、不会隐式转换为整数的枚举。 |
| [cpp11_friend](cpp11/cpp11_friend/main.cpp) | 展示 C++11 的友元声明简化，以及通过类型别名声明友元。 |
| [cpp11_quick_init](cpp11/cpp11_quick_init/main.cpp) | 在类成员声明处提供默认初始化值，减少构造函数重复赋值。 |
| [cpp11_union](cpp11/cpp11_union/main.cpp) | 演示放宽后的联合体成员规则，以及含非平凡成员时的生命周期管理。 |
| [cpp11_longlong](cpp11/cpp11_longlong/main.cpp) | 使用标准化的 `long long` 整数类型表示更大范围的整数。 |
| [cpp11_noexcept](cpp11/cpp11_noexcept/main.cpp) | 用 `noexcept` 声明函数不抛异常，并查询表达式是否可能抛出。 |
| [cpp11_static_assert](cpp11/cpp11_static_assert/main.cpp) | 用 `static_assert` 在编译期检查类型、常量或模板约束。 |
| [cpp11_default_delete](cpp11/cpp11_default_delete/main.cpp) | 用 `= default` 请求默认实现、用 `= delete` 明确禁用函数。 |
| [cpp11_pod](cpp11/cpp11_pod/main.cpp) | 介绍 POD 相关概念，以及平凡类型和标准布局类型的区别。 |
| [cpp11_call_once](cpp11/cpp11_call_once/main.cpp) | 用 `std::call_once` 和 `std::once_flag` 保证初始化逻辑只执行一次。 |
| [cpp11_async](cpp11/cpp11_async/main.cpp) | 通过 `std::async` 启动异步任务，并用 `std::future` 获取结果。 |
| [cpp11_atomic](cpp11/cpp11_atomic/main.cpp) | 使用原子类型执行线程间安全的读写和原子操作。 |
| [cpp11_condition](cpp11/cpp11_condition/main.cpp) | 用条件变量在线程间等待和通知共享状态变化。 |
| [cpp11_mutex](cpp11/cpp11_mutex/main.cpp) | 用互斥锁保护共享数据，并演示锁的基本用法。 |
| [cpp11_this_thread](cpp11/cpp11_this_thread/main.cpp) | 使用 `std::this_thread` 获取当前线程信息、休眠或让出执行权。 |
| [cpp11_thread](cpp11/cpp11_thread/main.cpp) | 创建和管理 `std::thread`，并演示线程启动与汇合。 |
| [cpp11_convert](cpp11/cpp11_convert/main.cpp) | 使用标准库函数在数值与字符串之间转换。 |
| [cpp11_chrono](cpp11/cpp11_chrono/main.cpp) | 使用 `std::chrono` 表示时钟、时间点和时间间隔。 |
| [cpp11_reference_qualifiers](cpp11/cpp11_reference_qualifiers/main.cpp) | 用成员函数引用限定符按左值/右值调用区分返回引用或值，避免临时对象产生悬空引用。 |

### C++14（10 个示例）

| 示例工程 | 内容介绍 |
| --- | --- |
| [cpp14_aggregate_class](cpp14/cpp14_aggregate_class/main.cpp) | 展示带有成员默认初始化的聚合类及其聚合初始化；本 target 另使用 C++20 `std::format`。 |
| [cpp14_auto_decltype](cpp14/cpp14_auto_decltype/main.cpp) | 展示函数返回类型推导，以及 `decltype(auto)` 对表达式类型和值类别的保留。 |
| [cpp14_binary_literal](cpp14/cpp14_binary_literal/main.cpp) | 使用 `0b` / `0B` 二进制整数字面量，并可用数字分隔符改善可读性。 |
| [cpp14_constexpr](cpp14/cpp14_constexpr/main.cpp) | 展示 C++14 放宽后的 `constexpr` 函数，例如允许局部变量、循环和分支。 |
| [cpp14_custom_literal](cpp14/cpp14_custom_literal/main.cpp) | 演示 C++14 对自定义字面量的扩展，包括更灵活的字面量运算符形式。 |
| [cpp14_lambda](cpp14/cpp14_lambda/main.cpp) | 使用泛型 lambda 参数和初始化捕获，编写可复用的闭包。 |
| [cpp14_shared_lock](cpp14/cpp14_shared_lock/main.cpp) | 用共享/独占锁演示读写并发；target 使用 C++20 `std::format`。 |
| [cpp14_transparent_comparator](cpp14/cpp14_transparent_comparator/main.cpp) | 使用透明比较器对关联容器进行异构查找，避免为查找键构造临时对象。 |
| [cpp14_unique_ptr](cpp14/cpp14_unique_ptr/main.cpp) | 展示 `std::make_unique`、数组管理和自定义删除器等 `unique_ptr` 用法。 |
| [cpp14_variable_templates](cpp14/cpp14_variable_templates/main.cpp) | 用变量模板为不同类型或模板参数提供编译期常量。 |

### C++17（31 个示例）

| 示例工程 | 内容介绍 |
| --- | --- |
| [cpp17_lambda](cpp17/cpp17_lambda/main.cpp) | 展示 C++17 lambda 的扩展用法，包括 `*this` 捕获等。 |
| [cpp17_if_switch](cpp17/cpp17_if_switch/main.cpp) | 在 `if` 和 `switch` 条件前声明初始化变量，缩小变量作用域。 |
| [cpp17_structured_binding](cpp17/cpp17_structured_binding/main.cpp) | 将数组、pair、tuple 或聚合对象拆分绑定到多个具名变量。 |
| [cpp17_byte](cpp17/cpp17_byte/main.cpp) | 使用语义上表示字节的 `std::byte`，避免把原始字节与普通整数混用。 |
| [cpp17_charconv](cpp17/cpp17_charconv/main.cpp) | 使用 `std::to_chars` / `std::from_chars` 进行低开销、区域设置无关的数字转换。 |
| [cpp17_filesystem1](cpp17/cpp17_filesystem1/main.cpp) | 使用 `std::filesystem::path` 处理路径，并查询文件状态和属性。 |
| [cpp17_filesystem](cpp17/cpp17_filesystem/main.cpp) | 使用 `std::filesystem` 创建、遍历、复制、重命名或删除文件与目录。 |
| [cpp17_search](cpp17/cpp17_search/main.cpp) | 将搜索算法作为搜索器传给 `std::search`，演示默认、Boyer–Moore 等搜索方式。 |
| [cpp17_shared_mutex](cpp17/cpp17_shared_mutex/main.cpp) | 使用 `std::shared_mutex` 支持多读者共享锁和写者独占锁。 |
| [cpp17_smart_pointer](cpp17/cpp17_smart_pointer/main.cpp) | 演示智能指针数组特化等增强，例如 `shared_ptr<T[]>` 的索引和自动释放。 |
| [cpp17_parallel_algorithms](cpp17/cpp17_parallel_algorithms/main.cpp) | 使用执行策略调用标准算法，比较顺序、并行或向量化执行方式。 |
| [cpp17_as_const](cpp17/cpp17_as_const/main.cpp) | 用 `std::as_const` 将左值转换为 const 引用，便于选择只读重载。 |
| [cpp17_string_view](cpp17/cpp17_string_view/main.cpp) | 使用不拥有字符内存的 `std::string_view` 查看字符串片段。 |
| [cpp17_optional](cpp17/cpp17_optional/main.cpp) | 用 `std::optional<T>` 表示可能存在、也可能缺失的一个值。 |
| [cpp17_variant](cpp17/cpp17_variant/main.cpp) | 用 `std::variant` 表示一组候选类型中的一个值，并进行安全访问。 |
| [cpp17_any](cpp17/cpp17_any/main.cpp) | 用 `std::any` 存放任意可拷贝类型，并在读取时检查实际类型。 |
| [cpp17_map_set](cpp17/cpp17_map_set/main.cpp) | 演示关联容器节点提取/合并、异构查找和免重复查找的插入接口。 |
| [cpp17_not_fn](cpp17/cpp17_not_fn/main.cpp) | 用 `std::not_fn` 包装可调用对象并反转其布尔结果。 |
| [cpp17_apply](cpp17/cpp17_apply/main.cpp) | 用 `std::apply` 将 tuple 元素展开为函数参数，并演示 tuple 构造辅助函数。 |
| [cpp17_invoke](cpp17/cpp17_invoke/main.cpp) | 用统一的 `std::invoke` 调用函数、函数对象、成员函数或成员指针。 |
| [cpp17_ctad](cpp17/cpp17_ctad/main.cpp) | 通过类模板参数推导，根据构造参数推断模板类型。 |
| [cpp17_template_auto](cpp17/cpp17_template_auto/main.cpp) | 在非类型模板参数中使用 `auto`，让编译器推导常量参数类型。 |
| [cpp17_fold_expressions](cpp17/cpp17_fold_expressions/main.cpp) | 用折叠表达式将参数包按运算符展开，简化变参模板计算。 |
| [cpp17_enum_init](cpp17/cpp17_enum_init/main.cpp) | 使用直接列表初始化创建作用域枚举值，并检查底层类型转换。 |
| [cpp17_aggregate](cpp17/cpp17_aggregate/main.cpp) | 展示含基类的聚合类型如何进行聚合初始化。 |
| [cpp17_attributes](cpp17/cpp17_attributes/main.cpp) | 使用 `[[nodiscard]]`、`[[maybe_unused]]`、`[[fallthrough]]` 等标准属性提示编译器。 |
| [cpp17_namespace](cpp17/cpp17_namespace/main.cpp) | 使用 `namespace A::B` 语法简洁地定义嵌套命名空间。 |
| [cpp17_u8_0x_literal](cpp17/cpp17_u8_0x_literal/main.cpp) | 演示 UTF-8 字符串字面量和十六进制浮点数字面量。 |
| [cpp17_type_traits](cpp17/cpp17_type_traits/main.cpp) | 使用标准类型特征及 `_v` / `_t` 辅助模板在编译期查询或变换类型。 |
| [cpp17_constexpr_if](cpp17/cpp17_constexpr_if/main.cpp) | 用 `if constexpr` 在编译期选择分支，并丢弃不适用于当前类型的代码。 |
| [cpp17_inline_variables](cpp17/cpp17_inline_variables/main.cpp) | 定义可安全放在头文件中的 inline 变量，避免多翻译单元重复定义。 |

### C++20（21 个示例）

| 示例工程 | 内容介绍 |
| --- | --- |
| [cpp20_jthread](cpp20/cpp20_jthread/main.cpp) | 使用 `std::jthread` 自动管理线程汇合，并演示协作式停止请求。 |
| [cpp20_ranges](cpp20/cpp20_ranges/main.cpp) | 结合 concepts 和 ranges，以约束、视图和管道组合范围算法。 |
| [cpp20_source_location](cpp20/cpp20_source_location/main.cpp) | 通过 `std::source_location` 获取调用点的文件名、行号和函数信息。 |
| [cpp20_span](cpp20/cpp20_span/main.cpp) | 用 `std::span` 将连续内存表示为非拥有视图，传递数组区间而无需复制。 |
| [cpp20_syncstream](cpp20/cpp20_syncstream/main.cpp) | 用 `std::osyncstream` 缓冲并同步多线程输出，减少交错文本。 |
| [cpp20_numbers](cpp20/cpp20_numbers/main.cpp) | 使用 `<numbers>` 中的标准数学常量，例如圆周率和自然对数底。 |
| [cpp20_format](cpp20/cpp20_format/main.cpp) | 使用 `std::format` 按格式字符串生成类型安全的文本。 |
| [cpp20_concepts](cpp20/cpp20_concepts/main.cpp) | 用 concept 描述模板参数要求，并让约束参与重载选择和错误诊断。 |
| [cpp20_compare](cpp20/cpp20_compare/main.cpp) | 使用 `<compare>` 中的比较支持设施和 strong/weak/partial ordering 分类。 |
| [cpp20_feature_test_macros](cpp20/cpp20_feature_test_macros/main.cpp) | 检查语言及标准库 feature-test 宏，以判断编译器实现了哪些功能。 |
| [cpp20_comparison_three_way](cpp20/cpp20_comparison_three_way/main.cpp) | 使用 `<=>` 三向比较运算符，并通过默认比较生成相关关系比较。 |
| [cpp20_designated_initializers](cpp20/cpp20_designated_initializers/main.cpp) | 按成员名称初始化聚合对象，提升含多个字段对象的初始化可读性。 |
| [cpp20_range_based_for_loop](cpp20/cpp20_range_based_for_loop/main.cpp) | 在范围 `for` 循环的初始化语句中声明临时变量，限制其作用域。 |
| [cpp20_consteval](cpp20/cpp20_consteval/main.cpp) | 用 `consteval` 声明立即函数，要求调用在编译期完成求值。 |
| [cpp20_constinit](cpp20/cpp20_constinit/main.cpp) | 用 `constinit` 要求静态或线程存储期变量进行常量初始化。 |
| [cpp20_coroutines](cpp20/cpp20_coroutines/main.cpp) | 使用协程机制及 `co_await` / `co_yield` 支持挂起与恢复；该 target 由多个源文件组成。 |
| [cpp20_constraint](cpp20/cpp20_constraint/main.cpp) | 使用 requires 子句、requires-expression 和概念约束模板参数。 |
| [cpp20_abbreviated_function_template](cpp20/cpp20_abbreviated_function_template/main.cpp) | 用带或不带 concept 约束的 auto 形参简写函数模板。 |
| [cpp20_lambda](cpp20/cpp20_lambda/main.cpp) | 对照 C++20 显式 this 捕获与按值捕获 *this。 |
| [cpp20_template_variable](cpp20/cpp20_template_variable/main.cpp) | 演示浮点值和结构化类类型非类型模板参数。 |
| [cpp20_bit](cpp20/cpp20_bit/main.cpp) | 使用 <bit> 中的字节序、位转换、位宽和位旋转等操作。 |

### C++23（3 个示例）

| 示例工程 | 内容介绍 |
| --- | --- |
| [cpp23_common](cpp23/cpp23_common/main.cpp) | 观察构造、拷贝/移动构造、赋值和析构的调用顺序；这是放在 C++23 工程中的对象语义演示，不是 C++23 新增语法。 |
| [cpp23_import](cpp23/cpp23_import/main.cpp) | 使用 `import std;` 导入标准库模块，展示 C++23 标准库模块的基本写法。 |
| [cpp23_deducing_this](cpp23/cpp23_deducing_this/main.cpp) | 使用显式对象参数推导调用对象类型和值类别，简化成员重载并支持递归 lambda。 |

### 附加工程：C++11 MySQL 客户端

[`cpp11_mysql`](cpp11_mysql/src/main.cpp) 不属于根目录汇总构建，也不是单独的语言特性示例。它通过 MySQL C 客户端 API 连接本机服务、执行 `SELECT VERSION()` 并显示服务器版本；构建和连接配置见[构建可选的 MySQL 示例](#构建可选的-mysql-示例)。

> **标准兼容性说明：** cpp14_aggregate_class 和 cpp14_shared_lock 使用 std::format，CMake 单独要求 C++20；cpp14_unique_ptr 源文件还含 C++17 折叠表达式，但 target 未单独声明更高标准，严格 C++14 构建可能需要调整该段。
>
> cpp23_common 是对象语义演示，不是 C++23 新特性。C++23 目录目前是少量示例，不代表完整的 C++23 特性覆盖；import std 还依赖编译器和标准库模块实现，当前示例按 GCC/libstdc++ 配置。

## 环境准备

- Windows 终端建议使用 PowerShell 7。
- CMake 3.25 或更新版本：仓库中的 `CMakePresets.json` 使用 schema version 6。[CMake 官方文档](https://cmake.org/cmake/help/v3.25/manual/cmake-presets.7.html#format)。
- 推荐使用 MinGW-w64 GCC 工具链，并确保 `cmake`、`gcc`、`g++`、`mingw32-make` 和 `gdb` 可从 `PATH` 找到。GCC 需要支持本次要构建的示例所用标准库特性；特别是 C++23 `import std;` 需要可用的 GCC/libstdc++ 模块支持。
- 使用 VS Code 时，建议安装 **CMake Tools** 和 **C/C++** 扩展。调试配置通过 GDB 启动。
- 仓库也提供 `ninja-clang` / `clangbuild` 预设，但其中 Clang 和 Ninja 使用了仓库作者机器上的绝对路径。要在其他环境使用，请先检查并修改对应的 `CMakePresets.json`。

## 导入工程

### 在 VS Code 中打开

1. 在 VS Code 中打开仓库根目录下的 `learning_cpp_standards.code-workspace`。
2. 工作区会显示 `cpp11`、`cpp11_mysql`、`cpp14`、`cpp17`、`cpp20` 和 `cpp23` 六个目录。
3. 学习标准特性时，建议在 VS Code 终端中进入一个标准目录（如 `cpp17`），单独配置和构建该子工程。

各子工程的 `.vscode/tasks.json` 提供 CMake configure/build/clean 任务；`.vscode/launch.json` 提供常用示例的 F5 调试配置。部分工程只列出了一部分 target 的调试项；其他示例可以通过 CMake Tools 选择调试 target，或按下文的命令行方式运行。

> 工作区设置和 `ninja-clang` 预设包含 `C:/sw`、`C:/msys64` 等本机工具路径。若这些路径在你的电脑上不存在，请按本机安装位置调整工作区设置或对应 preset；使用 MinGW 预设时也需要保证工具命令在 `PATH` 中。

### 使用其他 CMake IDE

可直接打开任一 `cppXX` 子目录作为 CMake 工程。每个标准目录的 `CMakePresets.json` 都提供 `mingw` configure preset 和 `mingwbuild` build preset。也可以从仓库根目录打开汇总工程，一次生成五个标准目录中的 targets。

## 编译和运行

### 单独构建一个标准（推荐）

下面以 C++17 为例。在仓库根目录打开 PowerShell：

```powershell
Set-Location .\cpp17
cmake --preset mingw
cmake --build --preset mingwbuild
.\build\mingw\bin\cpp17_structured_binding.exe
```

也可以只构建一个 target：

```powershell
cmake --build --preset mingwbuild --target cpp17_structured_binding
```

其他子工程只需将 `cpp17` 和 `cpp17_structured_binding` 换成对应的目录名和 target 名。构建产物位于该子工程的 `build/mingw/bin/`。

### 一次构建五个标准工程

在仓库根目录执行：

```powershell
cmake --preset mingw
cmake --build --preset mingwbuild
.\build\mingw\bin\cpp20_ranges.exe
```

根工程只汇总 `cpp11`、`cpp14`、`cpp17`、`cpp20` 和 `cpp23`，不会构建独立的 `cpp11_mysql`。整体构建产物位于根目录的 `build/mingw/bin/`；单独构建子工程的产物位于 `cppXX/build/mingw/bin/`。这两种方式使用不同的构建目录。

### 构建 C++23 `import std;` 示例

`cpp23_import` 除常规 CMake 构建外，还需要先在**同一个构建目录**生成 libstdc++ 的标准库模块缓存。以下是在单独构建 `cpp23` 子工程时的 PowerShell 命令：

```powershell
Set-Location .\cpp23
cmake --preset mingw
Push-Location .\build\mingw
g++ -std=c++23 -fmodules-ts -fsearch-include-path -c bits/std.cc
Pop-Location
cmake --build --preset mingwbuild --target cpp23_import
```

如果使用根目录的汇总构建，则在根目录配置后，将上例的模块缓存工作目录改为 `build/mingw`，再从根目录构建 `cpp23_import`。模块缓存必须由该构建所用的同一 GCC、以 C++23 模式生成；更换编译器或标准后请重新生成缓存。VS Code 的 `cpp23/.vscode/tasks.json` 也提供了 `GCC: build std module (mingw)` 任务。

### 构建可选的 MySQL 示例

`cpp11_mysql` 使用 MySQL C 客户端 API（`mysql.h` 和 `mysql` 导入库）。其 preset 默认假设 MySQL 文件位于 `C:/Program Files/MySQL/MySQL Server 8.0`，目录下应有 `include`、`lib` 和运行时 `libmysql.dll`。若安装位置不同，在该目录中配置时覆盖 `CMAKE_INSTALL_PREFIX`：

```powershell
Set-Location .\cpp11_mysql
cmake --preset mingw -DCMAKE_INSTALL_PREFIX="C:/path/to/mysql-client"
cmake --build --preset mingwbuild
.\build\mingw\bin\cpp11_mysql.exe
```

运行连接示例前，需要启动本机 MySQL 服务，并按实际环境修改 `cpp11_mysql/src/main.cpp` 中的主机、端口、用户名、密码和数据库设置。

## 在 VS Code 中运行和调试

1. 先在对应子工程目录中执行一次 configure 和 build，或运行任务 **`CMake: build (mingw build)`**。
2. 打开要学习的源文件，在运行与调试面板选择该工程提供的配置（例如 `调试 cpp17_lambda (F5)`）。
3. 按 **F5** 开始调试；在代码中设置断点后可单步执行、查看变量和调用堆栈。

各 `launch.json` 中的程序路径指向该子工程的 `build/mingw/bin/`，并通过 `gdb` 调试。因此首次调试前必须先构建对应的可执行文件，且 `gdb` 需要能从终端找到。若当前目录的 launch 配置中没有目标示例，可在 CMake Tools 中选择对应的 debug target，或使用终端直接运行该程序。

## 添加新的特性示例

1. 在对应标准目录下创建特性子目录和 `main.cpp`，例如 `cpp20/cpp20_my_feature/main.cpp`。
2. 在对应的 `CMakeLists.txt` 中添加 `add_executable(cpp20_my_feature cpp20_my_feature/main.cpp)`。
3. 如果示例要求比工程默认值更新的语言标准，使用 `target_compile_features` 为该 target 单独声明标准。
4. 重新执行 configure/build，再运行或调试新 target。
