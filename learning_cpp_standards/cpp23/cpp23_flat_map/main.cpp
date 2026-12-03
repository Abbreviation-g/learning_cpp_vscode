#include <concepts>
#include <flat_map>
#include <iostream>
#include <ostream>
#include <ranges>
// C++23中头文件flat_map的使用
// https://blog.csdn.net/fengbingchun/article/details/170806271

// C++23中增加的头文件<flat_map>中引入了两个新的关联容器：std::flat_map和std::flat_multimap。
// 它们可以看作std::map和std::multimap的另一种实现形式，都是键有序，
// std::flat_map和std::map不允许有重复键，std::flat_multimap和std::multimap允许有重复键，
// 主要区别在于底层数据存储结构不同。std::map 和 std::multimap通常采用红黑树(Red-Black Tree,
// 节点式容器)实现， 而std::flat_map和std::flat_multimap采用排序的连续序列容器存储键和值
// (默认使用两个独立的序列容器std::vector，分别存储Key和Value)。

// std::flat_map适合查找操作较多、插入和删除操作相对较少的场景。
// 大量插入和删除操作通常更适合使用std::map。读多写少、需要遍历、对缓存敏感、省内存使用std::flat_map；元素数量巨大、频繁插入/删除、需要迭代器长期稳定使用std::map。

template<typename T>
// 要求 const T 可以通过 ostream 的左移运算符输出。
concept StreamInsertable = requires(std::ostream &out, const T &value) {
    { out << value } -> std::same_as<std::ostream &>;
};

template<typename Map>
// 要求类型可遍历，并提供关联容器常见的键类型和值类型。
concept MapLike = std::ranges::input_range<const Map> && requires {
    typename Map::key_type; // 容器键的类型
    typename Map::mapped_type; // 容器值的类型
};

template<typename Map>
// 要求 MapLike 的键和值都可输出，满足 print_map 的使用方式。
concept PrintableMap = MapLike<Map> && StreamInsertable<typename Map::key_type> &&
                       StreamInsertable<typename Map::mapped_type>;

template<typename Map>
    requires PrintableMap<Map>
void print_map(const Map &map) {
    for (const auto &[key, value] : map) {
        std::cout << key << ": " << value << ", ";
    }
    std::cout << std::endl;
}
void test_flat_map() {
    std::flat_map<int, std::string> data{ { 3, "tree" }, { 2, "two" }, { 1, "one" } };
    print_map(data);

    data.insert({ 4, "four" });
    data[5] = "five";

    std::cout << "data[2]=" << data.at(2) << std::endl;

    if (auto iter = data.find(3); iter != data.end()) {
        std::cout << "found: " << iter->first << " : " << iter->second << std::endl;
    }

    if (data.contains(4)) {
        std::cout << "key 4 exists\n";
    }
    data.erase(1);
    print_map(data);

    const auto &keys = data.keys();
    const auto &values = data.values();
    std::cout << "keys size: " << keys.size() << "; values size: " << values.size() << std::endl;
}

class Test {
public:
    int i{ 0 };
};
std::ostream &operator<<(std::ostream &out, const Test &t) {
    return out << "Test" << t.i;
}

int test_flat_multimap() {
    std::flat_multimap<int, std::string> data{ { 1, "apple" }, { 2, "banana" }, { 1, "orange" },
        { 3, "grape" }, { 2, "pear" } };

    for (const auto &[key, value] : data) {
        std::cout << key << " : " << value << std::endl;
    }

    data.insert({ 1, "watermelon" });
    data.emplace(2, "peach");

    auto [first, last] = data.equal_range(1);
    for (auto iter = first; iter != last; ++iter) {
        std::cout << iter->first << " : " << iter->second << std::endl;
    }

    std::cout << "count of key 2: " << data.count(2) << std::endl;

    data.erase(2);

    for (const auto &[key, value] : data) {
        std::cout << key << " : " << value << std::endl;
    }

    std::flat_multimap<int, Test> map2{ { 1, { 1 } }, { 2, { 2 } } };
    print_map(map2);
    return 0;
}

int main() {
    test_flat_map();
    std::cout << "------------" << std::endl;
    test_flat_multimap();
}