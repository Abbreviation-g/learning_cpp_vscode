#pragma once

#include <concepts>
#include <cstddef>
#include <functional>
#include <iostream>
#include <memory>
#include <ostream>
#include <ranges>
#include <string>
#include <type_traits>
#include <vector>

// https://blog.csdn.net/m0_74189279/article/details/171158129
// C++20 概念与约束示例

// 背景：模板通常需要对类型和表达式提出要求，例如某类型是否支持特定运算。
// Concepts 允许把这类编译期条件命名并用于模板接口，使使用者能更早看到类型是否符合要求。
// 约束还会参与模板候选的筛选与重载选择；它描述的是接口条件，不负责在运行时验证数据。
// 与传统模板替换技巧相比，显式约束通常更容易阅读和诊断，但并不覆盖所有元编程场景。

// 一、requires-expression 中简单要求与嵌套要求的语义对比。
// 简单要求只检查表达式是否合法；嵌套要求还会判断内部布尔条件是否为 true。
namespace cpp20_constraint::requirement_semantics {
// 嵌套要求会计算布尔条件；只有两个条件都为 true，概念才满足。
template<typename T>
concept NestedRequirement = requires {
    requires sizeof(T) <= sizeof(long);
    requires std::is_class_v<T>;
};

// 简单要求只检查表达式是否合法，不检查表达式求值结果是否为 true。
template<typename T>
concept SimpleRequirement = requires {
    sizeof(T) <= sizeof(long);
    std::is_class_v<T>;
};

struct SmallClass {
    char value;
};

struct LargeClass {
    char value[sizeof(long) + 1];
};

static_assert(NestedRequirement<SmallClass>);
static_assert(!NestedRequirement<int>);
static_assert(!NestedRequirement<LargeClass>);

static_assert(SimpleRequirement<SmallClass>);
static_assert(SimpleRequirement<int>);
static_assert(SimpleRequirement<LargeClass>);

// sizeof(void) 本身不合法，因此两种要求都不满足。
static_assert(!NestedRequirement<void>);
static_assert(!SimpleRequirement<void>);

// SmallClass 同时满足大小和类类型条件；int 虽然满足大小条件，但不是类类型。
// SimpleRequirement 对表达式的结果不作真假判断，所以 int 和 LargeClass 仍满足它。
} // namespace cpp20_constraint::requirement_semantics

// 二、常见要求类别及其组合示例：简单要求、类型要求、复合要求和嵌套要求。
// 这里进一步把这些要求组合成可检查范围及其元素是否可输出的概念。
namespace cpp20_constraint::basic_requirements {
// 简单要求：只要 a + b 这个表达式能够形成，Addable 就满足；
// 这里不会限制加法表达式的结果类型或运行时结果。
template<typename T>
concept Addable = requires(T a, T b) {
    a + b;
};

// 类型要求：typename 用于检查嵌套类型存在，不要求创建该类型的对象。
template<typename T>
concept HasValueType = requires {
    typename T::iterator;
    typename T::value_type;
};

// 复合要求：花括号中的表达式必须有效，-> 后的类型约束还检查表达式结果。
// 此处要求左移表达式返回 std::ostream&，因此可支持连续的流插入操作。
template<typename T>
concept StreamInsertable = requires(std::ostream &out, const T &value) {
    { out << value } -> std::same_as<std::ostream &>;
};

// range_reference_t 取得遍历范围时解引用元素的引用类型，
// 因而这里检查的是范围实际提供的元素类型，而不是容器本身。
template<typename T>
concept RangeValueStreamable =
    StreamInsertable<std::ranges::range_reference_t<const T>>;

// input_range<const T> 要求 const T 可作为输入范围遍历；
// 与元素可输出条件通过 && 合并后，两项都必须满足。
template<typename T>
concept Rangeable =
    std::ranges::input_range<const T> && RangeValueStreamable<T>;

// 将嵌套类型检查与可遍历、元素可输出的要求合并成一个可复用概念。
template<typename T>
concept RangeStreamable = HasValueType<T> && Rangeable<T>;

// a + b 的结果允许隐式转换为 T；a += b 则必须不抛异常且返回 T&。
// noexcept 放在结果类型约束之前，表示对该表达式增加不抛异常要求。
template<typename T>
concept ConvertibleAddable = requires(T a, T b) {
    { a + b } -> std::convertible_to<T>;
    { a += b } noexcept -> std::same_as<T &>;
};

// 这些函数声明展示如何把概念直接用于模板参数；不满足约束的类型不会成为可行候选。
template<requirement_semantics::NestedRequirement T>
void print_size(const T &value);

template<Addable T>
void add_and_print(const T &left, const T &right);

template<RangeStreamable T>
void print_range(const T &range);

template<ConvertibleAddable T>
void add_assign_and_print(T &left, const T &right);

void test();
} // namespace cpp20_constraint::basic_requirements

// 约束语法和偏序章节共用的基础类型概念，集中定义以保持同一条件的身份一致。
namespace cpp20_constraint::type_constraints {
// 要求 T 是整型；bool、字符类型和各类整数类型也满足该条件。
template<typename T>
concept Integral = std::is_integral_v<T>;

// 要求 T 是浮点类型，例如 float、double 或 long double。
template<typename T>
concept FloatingPoint = std::is_floating_point_v<T>;
} // namespace cpp20_constraint::type_constraints

// 三、概念的几种使用形式：约束模板参数、requires 子句、requires-expression 和受约束占位符。
// 这些函数以相同的“数值类型”条件展示不同语法入口。
namespace cpp20_constraint::constraint_usage {
// 形式一：直接在模板参数列表中指定概念，T 必须满足 Integral。
template<type_constraints::Integral T>
void constrained_template_parameter(T value);

// 形式二：requires 子句位于模板参数列表之后；|| 表示满足整型或浮点型即可。
template<typename T>
    requires type_constraints::Integral<T> || type_constraints::FloatingPoint<T>
void leading_requires_clause(T value);

// 形式三：尾置 requires 子句表达与前例相同的约束，位置不同但约束含义相同。
template<typename T>
void trailing_requires_clause(T value)
    requires type_constraints::Integral<T> || type_constraints::FloatingPoint<T>;

// 形式四：requires 子句中嵌套 requires-expression，检查成员表达式是否都有效。
template<typename T>
    requires requires(T value) {
        value.size();
        value + value;
    }
void requires_expression_constrained(T value);

// 形式五：auto 参数上的概念约束会形成 abbreviated function template。
void constrained_placeholder(type_constraints::Integral auto value);

// 将临时要求命名，便于正反例 static_assert 复用。
template<typename T>
concept HasSizeAndAdd = requires(T value) {
    value.size();
    value + value;
};

void test();
} // namespace cpp20_constraint::constraint_usage

// 约束组合与偏序示例共用的基础条件，保证相同的概念在各示例中保持一致。
namespace cpp20_constraint::constraint_traits {
// 要求 T 可以通过右值构造新对象。
template<typename T>
concept MoveConstructible = std::is_move_constructible_v<T>;

// 要求 T 可以通过左值构造新对象。
template<typename T>
concept CopyConstructible = std::is_copy_constructible_v<T>;

// 同时要求 T 满足移动构造和复制构造条件。
template<typename T>
concept MoveAndCopyConstructible =
    MoveConstructible<T> && CopyConstructible<T>;
} // namespace cpp20_constraint::constraint_traits

// 四、约束组合：演示合取、析取、逻辑非，以及对参数包应用折叠表达式。
// 组合后的概念仍可作为模板约束使用，复杂条件可以按语义拆分并命名。
namespace cpp20_constraint::constraint_composition {
// 合取两个条件：T 必须是整型，并且可写入 std::ostream。
template<typename T>
concept IntegralAndPrintable =
    std::integral<T> && basic_requirements::StreamInsertable<T>;

// 析取两个条件：T 是整型或浮点型时满足该概念。
template<typename T>
concept Number = std::integral<T> || std::floating_point<T>;

// 对布尔条件取反，要求 T 不是指针类型。
template<typename T>
concept NonPointer = !std::is_pointer_v<T>;

// 折叠表达式将同一约束应用于参数包中的每个类型；
// && 折叠要求所有参数均可移动构造且可复制构造，空参数包也满足合取结果。
template<typename... T>
    requires(constraint_traits::MoveAndCopyConstructible<T> && ...)
void print_all_types(T...);

void test();
} // namespace cpp20_constraint::constraint_composition

// 五、约束偏序：多个重载都可行时，编译器根据约束蕴含关系选择更受约束的模板。
namespace cpp20_constraint::constraint_ordering {
// 整型实参同时满足两个重载；受 Integral 约束的重载比无约束重载更具体。
template<type_constraints::Integral T>
void describe(T value);

template<typename T>
void describe(T value);

// 第二个重载同时要求移动和复制构造；它复用命名概念，使编译器能识别
// MoveAndCopyConstructible 比单独的 MoveConstructible 增加了约束。
template<typename T>
    requires constraint_traits::MoveConstructible<T>
void describe_constructibility(T value);

template<typename T>
    requires constraint_traits::MoveAndCopyConstructible<T>
void describe_constructibility(T value);

void test();
} // namespace cpp20_constraint::constraint_ordering

// 实际示例一：把哈希调用能力作为键类型的接口要求，避免在模板实现深处才出现错误。
namespace cpp20_constraint::hash_constraints {
// requires-expression 检查 std::hash<T>{}(value) 可调用，且结果可转换为 std::size_t。
template<typename T>
concept HashKey = requires(T value) {
    { std::hash<T>{}(value) } -> std::convertible_to<std::size_t>;
};

template<HashKey Key, typename Hash = std::hash<Key>>
class HashMap {
public:
    // Hash 可由调用者定制；未指定时使用 std::hash<Key>。
    bool insert(const Key &key);
};

void test();
} // namespace cpp20_constraint::hash_constraints

// 实际示例二：将多个接口要求组合起来，约束一个可遍历并能打印整型元素的范围。
namespace cpp20_constraint::printable_ranges {
// begin()/end() 必须返回 T::iterator；value_type 必须是整型，
// 并且该元素类型必须支持写入 ostream。requires requires 用于嵌套后一项检查。
template<typename T>
concept PrintableIntegralRange = requires(T range) {
    { range.begin() } -> std::same_as<typename T::iterator>;
    { range.end() } -> std::same_as<typename T::iterator>;
    requires std::integral<typename T::value_type>;
    requires requires(std::ostream &out, typename T::value_type value) {
        out << value;
    };
};

template<PrintableIntegralRange Range>
void print_range(const Range &range);

void test();
} // namespace cpp20_constraint::printable_ranges

// 实际示例三：用迭代器概念约束构造函数模板，避免整数数量和初始值参数
// 被误选为迭代器区间。
namespace cpp20_constraint::iterator_constrained_vector {
// 该概念检查前置递增和解引用表达式是否合法。
template<typename T>
concept Iterator = requires(T iterator) {
    ++iterator;
    *iterator;
};

template<typename T>
class Vector {
public:
    using iterator = T *;

    Vector();

    // 仅当两个参数满足迭代器要求时，才参与构造函数重载决议。
    template<Iterator InputIterator>
    Vector(InputIterator first, InputIterator last);

    // 元素数量与初始值构造不会被误判为迭代器区间构造。
    explicit Vector(std::size_t count, const T &value = T());

    void push_back(const T &value);

private:
    iterator start_ = nullptr;
    iterator finish_ = nullptr;
    iterator storageEnd_ = nullptr;
};

void test();
} // namespace cpp20_constraint::iterator_constrained_vector

// 六、SFINAE 与 Concepts
// SFINAE（Substitution Failure Is Not An Error）利用模板替换失败排除不满足条件的候选项，
// 常借助 std::enable_if、decltype 等模板机制表达约束，逻辑容易分散在类型表达式中。
// Concepts 可将语义要求命名为概念，并直接用于模板参数或 requires 子句，
// 使约束更易读，也能让编译器给出更清晰的约束诊断。
// 本节以“参数必须是整型”为例对比两种写法；Concepts 并非所有 SFINAE 用法的机械替代。
namespace cpp20_constraint::sfinae_concept_comparison {
// C++17 写法：当 T 不是整型时，enable_if_t 没有 type，模板替换失败，
// 因而该函数模板从候选集中移除。
template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
void with_enable_if(T value);

// C++20 写法：把同一条件直接声明为模板约束，接口意图更清楚，诊断也更聚焦。
template<std::integral T>
void with_concept(T value);
} // namespace cpp20_constraint::sfinae_concept_comparison

// 以下是前述函数模板和类模板成员的定义，与声明分开排列在同一头文件中。
// 模板定义必须在实例化点可见；非模板 test() 函数的定义则放在对应 .cpp 文件中。
namespace cpp20_constraint::basic_requirements {
template<requirement_semantics::NestedRequirement T>
void print_size(const T &value) {
    std::cout << "sizeof(T) = " << sizeof(value) << '\n';
}

template<Addable T>
void add_and_print(const T &left, const T &right) {
    std::cout << "left + right = " << left + right << '\n';
}

template<RangeStreamable T>
void print_range(const T &range) {
    using ValueType = typename T::value_type;
    std::cout << "value_type size: " << sizeof(ValueType) << ", values: ";

    for (const auto &value : range) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

template<ConvertibleAddable T>
void add_assign_and_print(T &left, const T &right) {
    std::cout << left + right << '\n';
    left += right;
    std::cout << left << '\n';
}
} // namespace cpp20_constraint::basic_requirements

namespace cpp20_constraint::constraint_usage {
template<type_constraints::Integral T>
void constrained_template_parameter(T value) {
    (void)value;
    std::cout << "constrained template parameter\n";
}

template<typename T>
    requires type_constraints::Integral<T> || type_constraints::FloatingPoint<T>
void leading_requires_clause(T value) {
    (void)value;
}

template<typename T>
void trailing_requires_clause(T value)
    requires type_constraints::Integral<T> || type_constraints::FloatingPoint<T>
{
    (void)value;
}

template<typename T>
    requires requires(T value) {
        value.size();
        value + value;
    }
void requires_expression_constrained(T value) {
    (void)value;
}

void constrained_placeholder(type_constraints::Integral auto value) {
    (void)value;
}
} // namespace cpp20_constraint::constraint_usage

namespace cpp20_constraint::constraint_composition {
template<typename... T>
    requires(constraint_traits::MoveAndCopyConstructible<T> && ...)
void print_all_types(T...) {
    std::cout << "all arguments are move- and copy-constructible\n";
}
} // namespace cpp20_constraint::constraint_composition

namespace cpp20_constraint::constraint_ordering {
template<type_constraints::Integral T>
void describe(T value) {
    (void)value;
    std::cout << "integral-constrained overload\n";
}

template<typename T>
void describe(T value) {
    (void)value;
    std::cout << "unconstrained overload\n";
}

template<typename T>
    requires constraint_traits::MoveConstructible<T>
void describe_constructibility(T value) {
    (void)value;
    std::cout << "move-constructible overload\n";
}

template<typename T>
    requires constraint_traits::MoveAndCopyConstructible<T>
void describe_constructibility(T value) {
    (void)value;
    std::cout << "move- and copy-constructible overload\n";
}
} // namespace cpp20_constraint::constraint_ordering

namespace cpp20_constraint::hash_constraints {
template<HashKey Key, typename Hash>
bool HashMap<Key, Hash>::insert(const Key &key) {
    const std::size_t hashValue = Hash{}(key);
    (void)hashValue;
    return true;
}
} // namespace cpp20_constraint::hash_constraints

namespace cpp20_constraint::printable_ranges {
template<PrintableIntegralRange Range>
void print_range(const Range &range) {
    for (const auto &value : range) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}
} // namespace cpp20_constraint::printable_ranges

namespace cpp20_constraint::iterator_constrained_vector {
template<typename T>
Vector<T>::Vector() = default;

template<typename T>
template<Iterator InputIterator>
Vector<T>::Vector(InputIterator first, InputIterator last) {
    while (first != last) {
        push_back(*first);
        ++first;
    }
}

template<typename T>
Vector<T>::Vector(std::size_t count, const T &value) {
    (void)count;
    (void)value;
}

template<typename T>
void Vector<T>::push_back(const T &value) {
    (void)value;
}
} // namespace cpp20_constraint::iterator_constrained_vector

namespace cpp20_constraint::sfinae_concept_comparison {
template<typename T, typename>
void with_enable_if(T value) {
    (void)value;
}

template<std::integral T>
void with_concept(T value) {
    (void)value;
}
} // namespace cpp20_constraint::sfinae_concept_comparison
