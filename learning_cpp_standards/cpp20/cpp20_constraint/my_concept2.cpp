#include "my_concept2.hpp"

#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace cpp20_constraint::basic_requirements {
void test() {
    static_assert(Addable<int>);
    static_assert(!Addable<std::vector<int>>);

    static_assert(HasValueType<std::vector<int>>);
    static_assert(!HasValueType<int>);

    static_assert(StreamInsertable<int>);
    static_assert(!StreamInsertable<std::vector<int>>);

    static_assert(RangeValueStreamable<std::vector<int>>);
    static_assert(Rangeable<std::vector<int>>);
    static_assert(RangeStreamable<std::vector<int>>);
    static_assert(!RangeStreamable<int>);

    static_assert(ConvertibleAddable<int>);
    static_assert(!ConvertibleAddable<std::vector<int>>);

    static_assert(requirement_semantics::NestedRequirement<requirement_semantics::SmallClass>);
    static_assert(!requirement_semantics::NestedRequirement<int>);
    static_assert(!requirement_semantics::NestedRequirement<requirement_semantics::LargeClass>);

    std::cout << "add: ";
    add_and_print(2, 3);

    std::cout << "range: ";
    print_range(std::vector<int>{ 1, 2, 3 });

    std::cout << "add assign:\n";
    int value = 4;
    add_assign_and_print(value, 5);

    std::cout << "nested requirement: ";
    print_size(requirement_semantics::SmallClass{});
}
} // namespace cpp20_constraint::basic_requirements

namespace cpp20_constraint::constraint_usage {
void test() {
    static_assert(type_constraints::Integral<int>);
    static_assert(type_constraints::Integral<unsigned>);
    static_assert(!type_constraints::Integral<double>);
    static_assert(type_constraints::FloatingPoint<double>);
    static_assert(!type_constraints::FloatingPoint<int>);

    static_assert(HasSizeAndAdd<std::string>);
    static_assert(!HasSizeAndAdd<int>);

    std::cout << "constrained template parameter: ";
    constrained_template_parameter(10);

    std::cout << "leading requires clause: ";
    leading_requires_clause(3.14);
    std::cout << "ok\n";

    std::cout << "trailing requires clause: ";
    trailing_requires_clause(20u);
    std::cout << "ok\n";

    std::cout << "requires-expression constraint: ";
    requires_expression_constrained(std::string{ "test" });
    std::cout << "ok\n";

    std::cout << "constrained placeholder: ";
    constrained_placeholder(-1);
    std::cout << "ok\n";
}
} // namespace cpp20_constraint::constraint_usage

namespace cpp20_constraint::constraint_composition {
void test() {
    // print_all_types(std::unique_ptr<int>{}); // unique_ptr 不能复制，不满足约束。
    print_all_types(1.1);
    print_all_types(1, 2, std::string{});
}
} // namespace cpp20_constraint::constraint_composition

namespace cpp20_constraint::constraint_ordering {
void test() {
    describe(1);
    describe("text");
    describe_constructibility(1.1);
    describe_constructibility(std::unique_ptr<int>{});
}
} // namespace cpp20_constraint::constraint_ordering

namespace cpp20_constraint::hash_constraints {
void test() {
    HashMap<int> integerKeys;
    HashMap<std::string> stringKeys;
    integerKeys.insert(1);
    stringKeys.insert("key");
    (void)integerKeys;
    (void)stringKeys;

    // HashMap<std::pair<std::string, int>> unsupported; // std::hash 未为该类型特化。
}
} // namespace cpp20_constraint::hash_constraints

namespace cpp20_constraint::printable_ranges {
void test() {
    std::vector<int> values{ 1, 2, 3 };
    print_range(values);

    std::vector<std::mutex> unsupportedValues;
    (void)unsupportedValues;
    // print_range(unsupportedValues); // 元素不是整型，也不能写入输出流。
}
} // namespace cpp20_constraint::printable_ranges

namespace cpp20_constraint::iterator_constrained_vector {
void test() {
    Vector<int> filled(10, 1);
    Vector<std::size_t> filledSize(10, 1);

    std::vector<int> source{ 1, 2, 3, 4, 5, 6 };
    Vector<std::size_t> fromRange(source.begin(), source.end());
    (void)filled;
    (void)filledSize;
    (void)fromRange;
}
} // namespace cpp20_constraint::iterator_constrained_vector
