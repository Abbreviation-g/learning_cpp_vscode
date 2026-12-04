#include <bits/utility.h>
#include <concepts>
#include <flat_set>
#include <functional>
#include <iostream>
#include <iterator>
#include <ranges>
// https://blog.csdn.net/fengbingchun/article/details/171159623
// C++23中头文件flat_set的使用
// C++23中增加的头文件
// <flat_set>中引入了两个新的关联容器：std::flat_set和std::flat_multiset。std::flat_set为有序、不允许重复元素的集合容器，而std::flat_multiset为有序、允许重复元素的集合容器。它们可以看作是std::set和std::multiset的一种替代实现，但底层数据结构和性能特点有明显区别，std::set和std::multiset通常使用红黑树等平衡树结构实现，而std::flat_set和std::flat_multiset使用连续存储的序列容器(默认是std::vector)保存有序元素。
// std::flat_multiset与
// std::flat_set非常相似。两者最大的区别是：std::flat_multiset允许保存多个等价元素。
// std::flat_set和std::flat_multiset适用于数据批量构建、构建后很少修改，适合频繁查找、遍历的情景。std::set和std::multiset适用于频繁插入和删除元素的情景。

template<typename T>
// 要求 const T 可以通过 ostream 的左移运算符输出。
concept StreamInsertable = requires(std::ostream &out, const T &value) {
    { out << value } -> std::same_as<std::ostream &>;
};
template<typename T>
    requires std::ranges::input_range<const T> &&
             StreamInsertable<std::ranges::range_value_t<const T>>
void print_collection(const T &t) {
    for (const auto &item : t) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
}

template<typename T>
// 要求 *T 可以通过 ostream 的左移运算符输出。
concept PointerStreamInsertable = requires(std::ostream &out, T &iter) {
    { out << *iter } -> std::same_as<std::ostream &>;
};
// 要求迭代器满足输入迭代器要求，且解引用结果可以写入输出流。
// Sentinel 可以是不同于 Iter 的结束标记类型，只需支持与 Iter 比较。
template<typename Iter, typename Sentinel>
    requires std::input_iterator<Iter> && PointerStreamInsertable<Iter> &&
             std::sentinel_for<Sentinel, Iter>
void print_range(Iter first, Sentinel last) {
    for (; first != last; ++first) {
        std::cout << *first << ' ';
    }
    std::cout << std::endl;
}

namespace ns1 {
void test_flat_set() {
    std::flat_set<int, std::greater<>> numbers{}; // std::greater<int>降序排列，默认升序
    numbers.insert(50);
    numbers.insert(20);
    numbers.insert(80);
    numbers.insert(10);
    numbers.insert(40);
    numbers.insert(60);
    numbers.insert(90);
    print_collection(numbers);

    auto [iter, inserted] = numbers.insert(50);
    std::cout << "inserted: " << std::boolalpha << inserted << std::endl; // false
    auto [iter2, inserted2] = numbers.insert(0);
    std::cout << "inserted2: " << std::boolalpha << inserted2 << std::endl; // true
    print_collection(numbers);

    auto it = numbers.find(40);
    if (it != numbers.end()) {
        std::cout << "found: " << *it << std::endl;
    }

    if (numbers.contains(60)) { // 判断是否存在
        std::cout << "60 exists\n";
    }

    numbers.erase(80);
    print_collection(numbers);

    auto lower = numbers.lower_bound(50); // 第一个不小于50的元素
    if (lower != numbers.end()) {
        std::cout << "lower_bound(50): " << *lower << std::endl;
    }

    auto upper = numbers.upper_bound(50); // 第一个大于50的元素
    if (upper != numbers.end()) {
        std::cout << "upper_bound(50): " << *upper << std::endl;
    }

    std::cout << "size: " << numbers.size() << std::endl;

    // std::sorted_unique 是一个标记，表示“我保证传入的元素已经按比较规则排好序，并且没有重复”。
    {
        std::vector<int> values{ 10, 20, 0, 0, 30, 40, 50, 50 };
        std::flat_set<int> numbers2{ std::sorted_unique, values };
        print_collection(numbers2); // 10 20 0 0 30 40 50 50
    }
    {
        std::vector<int> values{ 10, 20, 0, 0, 30, 40, 50, 50 };
        std::flat_set<int> numbers2{ values };
        print_collection(numbers2); // 0 10 20 30 40 50
    }
}

void test_flat_multiset() {
    std::flat_multiset<int> numbers{};
    numbers.insert(50);
    numbers.insert(20);
    numbers.insert(80);
    numbers.insert(20);
    numbers.insert(40);
    numbers.insert(20);
    numbers.insert(60);
    print_collection(numbers);

    auto it = numbers.find(20);
    if (it != numbers.end()) {
        std::cout << "found: " << *it << std::endl;
    }

    std::cout << "count(20): " << numbers.count(20) << std::endl; // 3

    auto [first, last] = numbers.equal_range(20); // 获取所有等价元素
    std::cout << "equal_range(20): ";
    print_range(first, last); // 20 20 20

    auto pos = numbers.find(20);
    if (pos != numbers.end()) {
        numbers.erase(pos); // 删除一个等价元素
    }

    std::cout << "after erase: ";
    print_collection(numbers); // 20 20 40 50 60 80

    numbers.erase(20); // 删除所有与20等价的元素
    std::cout << "after erase: ";
    print_collection(numbers); // 40 50 60 80

    // std::sorted_equivalent 是传给 std::flat_multiset
    // 构造函数的标记，表示：传入范围已经按比较规则排好序，且允许有等价元素重复出现。
    {
        std::vector<int> values{ 100, 10, 20, 20, 30, 30, 40, 50 };
        std::flat_multiset<int> numbers2(std::sorted_equivalent, values);
        print_collection(numbers2); // 100 10 20 20 30 30 40 50
    }
    {
        std::vector<int> values{ 100, 10, 20, 20, 30, 30, 40, 50 };
        std::flat_multiset<int> numbers2(values);
        print_collection(numbers2); // 10 20 20 30 30 40 50 100
    }
}
} // namespace ns1
int main() {
    ns1::test_flat_set();
    std::cout << "---------------" << std::endl;
    ns1::test_flat_multiset();
}
