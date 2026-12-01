#include <sys/stat.h>
#include <cstdint>
#include <iostream>
#include <concepts>
#include <type_traits>
#include <utility>
#include <vector>
// C++20中头文件concepts的使用
// https://blog.csdn.net/fengbingchun/article/details/142618418

//  <concepts>是C++20中新增加的头文件，此头文件是concepts库的一部分，主要用于模板编程、泛型编程。包括

//   1.core language concepts：

//   std::same_as：指定一种类 型(type)与另一种类型是否相同。
//   std::derived_from：指定一种类型是否派生自另一种类型。
//   std::convertible_to：指定一种类型是否可以隐式转换为另一种类型。
//   std::common_reference_with：指定两种类型是否共享一个公共的引用类型。
//   std::common_with：指定两种类型是否共享一个公共类型。
//   std::integral：指定类型是否为整数类型。
//   std::signed_integral：指定类型是否为有符号的整数类型。
//   std::unsigned_integral：指定类型是否为无符号的整数类型。
//   std::floating_point：指定类型是否为浮点类型。
//   std::assignable_from：指定一种类型是否可以从另一种类型分配。
//   std::swappable、std::swappable_with：指定类型是否可以交换。
//   std::destructible：指定该类型的对象是否可以被销毁。
//   std::default_initializable：指定类型的对象是否可以默认构造。
//   std::move_constructible：指定类型的对象是否可以进行移动构造。
//   std::copy_constructible：指定类型的对象可以被拷贝构造和移动构造。

namespace ns1 {
    struct A {
    public:
        int x, y;
        bool operator==(const A& other) const {
            return x == other.x && y == other.y;
        }
    };
    struct B {
    public:
        int x, y;
        // 编译器自动生成 <=>, ==, !=, <, <=, >, >=
        auto operator<=>(const B& other) const = default;
        auto operator()() const {
            return x % 2 == 0;
        }
    };
    struct C : public A {
        C(C&&) = default;
        C& operator=(C&&) = delete;
    };
    struct D : private A {
        int x, y;
        D() = delete;
        auto operator()() {
            return x + y;
        }
        ~D() = delete;
    };
    using INT = int;
    using FLOAT = float;
    void test_concepts_core_lanuage() {
        //   std::same_as：指定一种类 型(type)与另一种类型是否相同。
        static_assert(!std::same_as<A, B>, "A and B are not the same"); // std::is_same_v<T, U>);
        static_assert(!std::is_same_v<A, B>, "A and B are not the same");
        //   std::derived_from：指定一种类型是否派生自另一种类型。
        static_assert(std::derived_from<C, A>);
        static_assert(!std::derived_from<A, C>);
        //   std::convertible_to：指定一种类型是否可以隐式转换为另一种类型。
        static_assert(std::convertible_to<C, A>);
        static_assert(!std::convertible_to<A, C>);
        //   std::common_reference_with：指定两种类型是否共享一个公共的引用类型。
        static_assert(std::common_reference_with<C, A>);
        static_assert(std::common_reference_with<A, C>);
        //   std::common_with：指定两种类型是否共享一个公共类型。
        static_assert(std::common_with<C, A>);
        static_assert(std::common_with<A, C>);
        static_assert(std::common_with<A, A>);
        static_assert(!std::common_with<D, A>);
        static_assert(!std::common_with<A, D>);
        //   std::integral：指定类型是否为整数类型。
        static_assert(std::integral<INT>);
        static_assert(std::integral<uint8_t>);
        static_assert(!std::integral<FLOAT>);
        static_assert(!std::integral<double>);
        //   std::signed_integral：指定类型是否为有符号的整数类型。
        static_assert(std::signed_integral<INT>);
        static_assert(!std::signed_integral<unsigned int>);
        //   std::unsigned_integral：指定类型是否为无符号的整数类型。
        static_assert(!std::unsigned_integral<INT>);
        static_assert(std::unsigned_integral<unsigned int>);
        //   std::floating_point：指定类型是否为浮点类型。
        static_assert(std::floating_point<double>);
        static_assert(std::floating_point<FLOAT>);
        //   std::assignable_from：指定一种类型是否可以从另一种类型分配。
        // 约束和检查是否可以将一个右值表达式（RHS）赋值给一个左值表达式（LHS）。
        //         2. 核心要求
        // 要使 std::assignable_from<LHS, RHS> 成立，必须满足以下条件：
        // ‌2.1 LHS 必须是左值引用‌：
        // LHS 必须是一个左值引用类型（例如 int&，而不是 int）。这是因为赋值操作的目标必须是一个可修改的左值对象。
        // ‌2.2 公共引用存在‌：
        // LHS 指向的类型和 RHS 指向的类型必须有一个公共的引用类型。这确保了两种类型在某种程度上是兼容的，可以相互转换或比较。具体来说，const
        // std::remove_reference_t<LHS>& 和 const std::remove_reference_t<RHS>& 必须共享一个公共引用类型。
        // ‌2.3 赋值表达式合法且返回正确类型‌：
        // 表达式 lhs = std::forward<RHS>(rhs) 必须是良构的（well-formed），并且其结果类型必须与 LHS 相同（即返回对左操作数的引用）。
        static_assert(std::assignable_from<std::string&, std::string>);
        static_assert(std::assignable_from<std::string&, const char*>);
        static_assert(!std::assignable_from<std::string, std::string>);
        static_assert(!std::assignable_from<std::string, std::string&>);
        static_assert(std::assignable_from<A&, C>);
        static_assert(!std::assignable_from<A&, D>);
        static_assert(std::assignable_from<A&, A>);
        //   std::swappable、std::swappable_with：指定类型是否可以交换。
        // 仅要求类型 T 的左值可以与其自身交换。
        static_assert(std::swappable<int>);
        static_assert(std::swappable<void*>);
        // 用于约束和检查两个类型 T 和 U 的表达式是否可以彼此交换值
        static_assert(std::swappable_with<int&, int&>);
        static_assert(std::swappable_with<uint32_t&, unsigned int&>);
        static_assert(std::swappable_with<unsigned char&, uint8_t&>);
        //   std::destructible：指定该类型的对象是否可以被销毁。
        static_assert(std::destructible<A>);
        static_assert(!std::destructible<D>);
        //   std::default_initializable：指定类型的对象是否可以默认构造。
        static_assert(std::default_initializable<A>);
        static_assert(!std::default_initializable<D>);
        //   std::move_constructible：指定类型的对象是否可以进行移动构造。
        static_assert(std::move_constructible<A>);
        static_assert(!std::move_constructible<D>);
        static_assert(std::move_constructible<C>);
        //   std::copy_constructible：指定类型的对象可以被拷贝构造和移动构造。
        static_assert(std::copy_constructible<A>);
        static_assert(!std::copy_constructible<D>);
        static_assert(!std::copy_constructible<C>);
    }
    template <typename T, typename U>
    void try_swap(T&& t, U&& u)
        requires std::swappable_with<T, U>
    {
        std::swap(std::forward<T>(t), std::forward<U>(u));
        std::cout << "Swap successful.\n";
    }
    void test_swapable() {
        static_assert(!std::swappable_with<int&, long&>);
        int a{ 1 };
        long b{ 2 };
        int c{ 3 };
        // try_swap(a, b);
        try_swap(a, c);
        A a1{ 2, 4 };
        A a2{ 5, 6 };
        // try_swap(A{}, A{});
        try_swap(a1, a2);
    }

    void test_concepts_comparison() {
        //      2.comparison concepts:

        //   std::equality_comparable，std::equality_comparable_with：用于检查指定类型是否支持==运算符 。
        static_assert(std::equality_comparable<A>);
        static_assert(std::equality_comparable<B>);
        static_assert(std::equality_comparable<C>);
        static_assert(!std::equality_comparable<D>);
        static_assert(std::equality_comparable_with<A, C>);
        static_assert(std::equality_comparable_with<C, A>);
        static_assert(std::equality_comparable_with<A, A>);
        static_assert(!std::equality_comparable_with<A, D>);
        //   std::totally_ordered，std::totally_ordered_with：用于检查指定类型是否支持所有比较操作符。
        static_assert(!std::totally_ordered<A>);
        static_assert(std::totally_ordered<B>);
        static_assert(std::totally_ordered_with<B, B>);
        static_assert(std::totally_ordered_with<B&, B>);
        static_assert(std::totally_ordered_with<B&, B&>);
    }

    struct E : public A {
    public:
        int x, y;
        E() = default;
        E(const E&) = default;
        E(E&&) = default;
        E& operator=(const E&) = default;
        E& operator=(E&&) = default;
        ~E() = default;
        auto operator<=>(const E& other) const = default;
        auto operator()(int i) const {
            return x % i == 0;
        }
        auto operator()() const {
            return (*this)(2);
        }
        auto operator()(int a, int b) const {
            return x == a && y == b;
        }
        auto operator()(const char* a, std::string b) const {
            return b == std::string{ a };
        }
        auto operator()(const char* a, const char* b) const {
            return std::string{ a } == std::string{ a };
        }
        auto operator()(std::string a, std::string b) const {
            return a == b;
        }
    };
    void test_concepts_object() {
        //          3.object concepts:

        //   std::movable:指定类型的对象是否可以进行移动构造和swapped。
        static_assert(std::movable<A>);
        static_assert(std::movable<B>);
        static_assert(std::movable<E>);
        static_assert(!std::movable<C>);
        static_assert(!std::movable<D>);
        //   std::copyable:指定类型的对象是否可以进行拷贝、移动和swapped。
        static_assert(std::copyable<A>);
        static_assert(std::copyable<B>);
        static_assert(!std::copyable<C>);
        //   std::semiregular:指定类型的对象是否可以进行拷贝、移动、swapped和默认构造。
        static_assert(std::semiregular<A>);
        static_assert(std::semiregular<B>);
        static_assert(std::semiregular<E>);
        static_assert(!std::semiregular<D>);
        //   std::regular：指定类型是否是regular的，即：template<class T>
        // concept regular = std::semiregular<T> && std::equality_comparable<T>;
        // 可以进行拷贝、移动、swapped和默认构造。 且支持==运算符
        static_assert(std::regular<A>);
        static_assert(std::regular<B>);
        static_assert(!std::regular<D>);
        static_assert(std::regular<E>);
    }
    void test_concepts_callable() {
        //       4.callable concepts:

        //   std::invocable、std::regular_invocable：检查给定的可调用对象是否可以被调用，即是否含有operator()。
        static_assert(!std::regular_invocable<A>);
        static_assert(std::regular_invocable<D>);
        static_assert(std::regular_invocable<E>);
        static_assert(std::invocable<E, int>);
        static_assert(std::invocable<E, unsigned int>);
        static_assert(std::invocable<E, char>);
        static_assert(std::invocable<E, short>);
        static_assert(std::invocable<E, long>);
        static_assert(std::invocable<E, double>);

        //   std::predicate：指定可调用类型是否是布尔谓词(boolean predicate)。
        static_assert(!std::predicate<A>);
        static_assert(std::predicate<B>);
        static_assert(std::predicate<E>);

        //   std::relation:指定可调用类型是否是二元关系(binary relation)。
        // 成立的前提是 R 必须是一个谓词（Predicate），并且能够接受 T 和 U 类型表达式的任意组合作为参数
        // 如果 R 是一个二元关系，那么它必须能够处理同类型参数（T,T 或 U,U）以及混合类型参数（T,U 或 U,T），并返回一个可转换为 bool 的结果
        static_assert(!std::relation<A, B, E>);
        static_assert(std::relation<E, int, int>);
        static_assert(std::relation<E, const char*, std::string>);
        static_assert(std::relation<E, const char*, std::string>);
    }

    void test_concepts_customization_point_objects() {
        //       5.customization point objects:

        //   std::ranges::swap:交换两个对象的值。
        int x{ 1 }, y{ -1 };
        std::cout << "x=" << x << ", y=" << y << std::endl;
        std::ranges::swap(x, y);
        std::cout << "x=" << x << ", y=" << y << std::endl;

        std::string addr1{ "TianJin" }, addr2{ "BeiJing" };
        std::cout << "addr1=" << addr1 << ", addr2=" << addr2 << std::endl;
        std::ranges::swap(addr1, addr2);
        std::cout << "addr1=" << addr1 << ", addr2=" << addr2 << std::endl;

        auto print = [](const std::vector<int>& vec) {
            for (const auto& value : vec)
                std::cout << value << ",";
            std::cout << std::endl;
        };

        std::vector vec1{ 1, 2, 3 }, vec2{ -1, -2, -3, -4, -5 };
        std::cout << "vec1: ";
        print(vec1);
        std::cout << "vec2: ";
        print(vec2);
        std::ranges::swap(vec1, vec2);
        std::cout << "vec1: ";
        print(vec1);
        std::cout << "vec2: ";
        print(vec2);

        // 因为 decltype(vec1) 得到的是变量的声明类型 std::vector<int>，不包含它作为左值表达式的引用属性。std::swappable_with
        // 用给定类型检查交换表达式；这里会按右值类别检查，而 std::ranges::swap 需要可交换的左值，因此断言失败。
        static_assert(!std::swappable_with<decltype(vec1), decltype(vec2)>);
        // 双括号里的 decltype((vec1)) 是 std::vector<int>&。
        static_assert(std::swappable_with<decltype((vec1)), decltype((vec2))>);

        static_assert(!std::is_reference_v<decltype(vec1)>);
        static_assert(std::is_reference_v<decltype((vec1))>); // 是否为‌引用类型
        static_assert(std::is_lvalue_reference_v<decltype((vec1))>); // 是否为‌左值引用类型

        static_assert(std::is_rvalue_reference_v<int&&>);
    }
} // namespace ns1

int main() {
    ns1::test_swapable();
    ns1::test_concepts_comparison();
    ns1::test_concepts_callable();
    ns1::test_concepts_core_lanuage();
    ns1::test_concepts_customization_point_objects();
    ns1::test_concepts_object();
}