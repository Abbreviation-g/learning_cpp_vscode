#include <concepts>
#include <iostream>
#include <iterator>
#include <ostream>
#include <ranges>
#include <string>
#include <type_traits>
#include <vector>
#include "my_concept.hpp"
#include "my_concept2.hpp"

// C++20中的约束与概念
// https://blog.csdn.net/fengbingchun/article/details/141526951

// 类模板、函数模板和非模板函数(通常是类模板的成员)可能与约束(constraint)相关联，该约束指定对模板参数的要求(requirements)，可用于选择最合适的函数重载和模板特化。约束是使用模板时需要通过模板参数满足的条件或要求。这些要求的命名集合称为概念(concept)。每个概念都是一个谓词(predicate)，在编译时进行评估，并成为模板接口的一部分，用作约束。由于在编译时评估约束，因此它们可以提供更有意义的错误消息和运行时安全性。约束是表达式，概念是定义这些表达式的一种方式。

// constraint：约束是一系列逻辑运算和操作数，用于指定对模板参数的要求。它们可以出现在要求表达式(requires
// expressions)中，也可以直接作为概念体(bodies of
// concepts)出现。requires关键字用于启动requires子句或requires表达式。

// 约束类型：

// (1),conjunctions:结合了使用与(&&)运算符的多个约束。

// (2).disjunctions:借助或(||)运算符组合的多个约束。

// (3).atomic constraints:特定要求的个体约束。

namespace ns_constranints {
// 仅允许整型或浮点型；|| 表示满足其中任一条件即可。
template<typename T>
    requires std::is_integral_v<T> || std::is_floating_point_v<T>
void print_value(T value) {
    std::cout << "value is: " << value << std::endl;
}

// 在编译期检查 std::ostream 是否可以通过 << 输出 T 类型的左值。
// requires 中的 cout 和 value 仅用于检查表达式，不会实际执行输出。
template<typename T>
concept Overloading_Left_Shift_Operator = requires(std::ostream &cout, T &value) { cout << value; };

// 仅当上述左移表达式有效时，print_something 才参与重载决议。
template<typename T>
    requires Overloading_Left_Shift_Operator<T>
void print_something(T value) {
    std::cout << "something is: " << value << std::endl;
}

struct NotStreamable {};

template<typename T>
concept CanPrintValue = requires(T value) { print_value(value); };
template<typename T>
concept CanPrintSomething = requires(T value) { print_something(value); };

struct Streamable {
    int value;

    friend std::ostream &operator<<(std::ostream &, const Streamable &);
};
std::ostream &operator<<(std::ostream &out, const Streamable &obj) {
    out << "value: " << obj.value;
    return out;
}
void test_assert() {
    static_assert(CanPrintValue<int>);
    static_assert(CanPrintValue<double>);
    static_assert(!CanPrintValue<std::string>);
    static_assert(CanPrintSomething<int>);
    static_assert(CanPrintSomething<std::string>);
    static_assert(!CanPrintSomething<NotStreamable>);
    static_assert(CanPrintSomething<Streamable>);

    static_assert(Overloading_Left_Shift_Operator<int>);
    static_assert(Overloading_Left_Shift_Operator<std::string>);
    static_assert(!Overloading_Left_Shift_Operator<NotStreamable>);
    static_assert(Overloading_Left_Shift_Operator<decltype(std::declval<Streamable>().value)>);
    static_assert(Overloading_Left_Shift_Operator<Streamable>);
}
void test() {
    print_value(42);
    print_value(3.14);
    print_something(42);
    print_something(std::string{ "C++20 concepts" });

    print_something(Streamable{ 10086 });
}
} // namespace ns_constranints

// concept:概念的目的是模拟语义类别，而不是语法限制。概念是一组命名的要求。概念的定义必须出现在命名空间范围内。概念的定义具有以下形式：

// template < template-parameter-list >
// concept concept-name attr(optional) = constraint-expression;

// (1).概念不能递归地引用自身，也不能受到约束。

// (2).不允许显式实例化(explicit instantiations)、显式特化(explicit
// specializations)或概念的部分特化(partial specializations of
// concepts)(约束的原始定义的含义不能改变)。

// (3).概念可以在id表达式(id-expression)中命名。如果约束表达式满足，则id表达式的值为真，否则为假。

// (4).概念也可以在类型约束(type-constraint)中命名，作为type template parameter declaration,
// placeholder type specifier, compound requirement的一部分。

// (5).在类型约束中，概念所采用的模板参数比其参数列表要求(demand)的少一个，因为上下文推断的类型被隐式地用作概念的第一个参数。
namespace ns_concept {
template<typename T>
concept Integral = std::is_integral_v<T> && sizeof(T) == sizeof(int);

template<typename T>
concept Unsigned_Integral = Integral<T> && std::is_unsigned_v<T>;

auto func(Integral auto &&value) {
    std::cout << "integer value is: " << value << std::endl;
}

template<typename T>
concept Container = requires(T t) {
    { std::size(t) } -> std::convertible_to<std::size_t>;
    { std::begin(t) } -> std::same_as<typename T::iterator>;
    { std::end(t) } -> std::same_as<typename T::iterator>;
};

template<Container C>
class ContainerWrapper {
private:
    C container;

public:
    explicit ContainerWrapper(C c) : container(c) {}
    void print() {
        for (auto it = container.begin(); it != container.end(); it++) {
            std::cout << *it << ", ";
        }
        std::cout << "; size: " << container.size() << std::endl;
        for (const auto &item : container) {
            std::cout << item << ", ";
        }
    }
};

template<typename T>
concept Container2 = requires(T &t, std::ostream &out) {
    // size() 的结果必须能转换为容器大小类型。
    { t.size() } -> std::convertible_to<std::size_t>;
    // 要求容器提供 begin() 和 end()。
    { t.begin() };
    { t.end() };
    // begin() 返回的类型必须满足迭代器要求，支持解引用和递增。
    requires std::input_or_output_iterator<decltype(t.begin())>;
    // end() 可以是不同类型的哨兵，但必须能与 begin() 返回的迭代器比较。
    requires std::sentinel_for<decltype(t.end()), decltype(t.begin())>;
    // 要求解引用迭代器得到的元素可以写入输出流。
    { out << *t.begin() } -> std::same_as<std::ostream &>;
};
template<typename C>
    requires Container2<C>
class ContainerWrapper2 {
private:
    C container;

public:
    explicit ContainerWrapper2(C c) : container(c) {}
    void print() {
        for (auto it = container.begin(); it != container.end(); it++) {
            std::cout << *it << ", ";
        }
        std::cout << "; size: " << container.size() << std::endl;
    }
};

void test() {
    func(6);
    // func(6.6); // error C2672: "func":未找到匹配的重载函数
    short val{ 8 };
    // func(val); // error C2672: "func":未找到匹配的重载函数

    std::vector<int> vec1{ 1, 2, 3 };
    ContainerWrapper wrapper1(vec1);
    wrapper1.print();

    std::vector<std::string> vec2{ "hello", "world", "!" };
    ContainerWrapper wrapper2(vec2);
    wrapper2.print();

    ContainerWrapper2 wrapper3{ vec2 };
    wrapper3.print();
}
} // namespace ns_concept

namespace ns_printable_range {
// 要求类型是 const 可遍历的输入范围，且循环中的 const 元素可以输出到流。
template<typename T>
concept PrintableInputRange =
    std::ranges::input_range<const T> &&
    requires(std::ostream &out,
        const std::remove_reference_t<std::ranges::range_reference_t<const T>> &item) {
        // range_reference_t 可能带引用；移除引用后再模拟 const auto& item。
        out << item;
    };

// 元素类型自定义了流插入运算符，因此可以由 print_v 输出。
struct PrintableValue {
    int value;

    friend std::ostream &operator<<(std::ostream &out, const PrintableValue &item) {
        return out << item.value;
    }
};

// 自定义范围提供 const begin/end，并保存可输出的元素。
struct CustomPrintableRange {
    std::vector<PrintableValue> values;

    auto begin() const {
        return values.begin();
    }
    auto end() const {
        return values.end();
    }
};

// 独立的原生数组示例，不依赖 STL 容器。
template<size_t size>
struct ArrayPrintableRange {
    PrintableValue values[size];

    const PrintableValue *begin() const {
        return values;
    }
    const PrintableValue *end() const {
        return values + size;
    }
};

// 没有 begin/end，不是可遍历范围。
struct NotARange {
    int value;
};

struct UnprintableValue {};

// 是范围，但元素没有流插入运算符。
struct RangeOfUnprintableValues {
    std::vector<UnprintableValue> values;

    auto begin() const {
        return values.begin();
    }
    auto end() const {
        return values.end();
    }
};

// 只能通过非 const 对象遍历，不能传给接受 const T& 的 print_v。
struct MutableOnlyRange {
    std::vector<PrintableValue> values;

    auto begin() {
        return values.begin();
    }
    auto end() {
        return values.end();
    }
};

// 仅接受满足 PrintableInputRange 的类型。
template<typename T>
    requires PrintableInputRange<T>
void print_v(const T &range) {
    for (const auto &item : range) {
        std::cout << item << ", ";
    }
    std::cout << std::endl;
}

// 通过 requires-expression 检查调用是否可行，用于编译期正反例测试。
template<typename T>
concept CanCallPrintV = requires(const T &value) { print_v(value); };

static_assert(CanCallPrintV<CustomPrintableRange>);
static_assert(CanCallPrintV<ArrayPrintableRange<10>>);
static_assert(!CanCallPrintV<NotARange>);
static_assert(!CanCallPrintV<RangeOfUnprintableValues>);
static_assert(!CanCallPrintV<MutableOnlyRange>);

// 实际调用合法的标准范围和自定义范围。
void test() {
    std::vector<int> numbers{ 1, 2, 3 };
    std::vector<std::string> words{ "hello", "world", "!" };
    CustomPrintableRange customRange{ { { 4 }, { 5 }, { 6 } } };
    ArrayPrintableRange arrayRange{ { { 7 }, { 8 }, { 9 } } };
    MutableOnlyRange mutableOnlyRange{ { { 1 }, { 2 }, { 3 }, { 4 } } };

    print_v(numbers);
    print_v(words);
    print_v(customRange);
    print_v(arrayRange);
    // print_v(mutableOnlyRange);
}
} // namespace ns_printable_range

int main() {
    std::cout << "--------------" << "\n";
    ns_constranints::test();
    std::cout << "--------------" << "\n";
    ns_constranints::test_assert();

    std::cout << "--------------" << "\n";
    ns_concept::test();
    std::cout << "--------------" << "\n";
    ns_printable_range::test();

    std::cout << "--------------" << "\n";
    test_concepts();

    std::cout << "--------------" << "\n";
    cpp20_constraint::basic_requirements::test();

    std::cout << "--------------" << "\n";
    cpp20_constraint::constraint_usage::test();

    std::cout << "--------------" << "\n";
    cpp20_constraint::constraint_composition::test();

    std::cout << "--------------" << "\n";
    cpp20_constraint::constraint_ordering::test();

    std::cout << "--------------" << "\n";
    cpp20_constraint::hash_constraints::test();

    std::cout << "--------------" << "\n";
    cpp20_constraint::printable_ranges::test();

    std::cout << "--------------" << "\n";
    cpp20_constraint::iterator_constrained_vector::test();
}