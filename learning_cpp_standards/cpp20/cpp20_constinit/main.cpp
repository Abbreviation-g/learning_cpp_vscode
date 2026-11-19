#include <iostream>
// 静态初始化 constinit
// https://blog.csdn.net/fengbingchun/article/details/140415414
namespace ns1 {
    // | 特性 | constinit | constexpr (变量) |
    // | --- | --- | --- |
    // | ‌核心语义‌ | ‌初始化时机‌：必须在静态初始化阶段完成 | ‌值的性质‌：值必须在编译期确定且不可变 |
    // | ‌隐含 const‌ | ‌否‌ (变量可被修改) | ‌是‌ (变量不可被修改) |
    // | ‌可用于常量表达式‌ | ‌否‌ (不能用作模板参数等) | ‌是‌ |
    // | ‌类型限制‌ | 无特殊限制 (只要初始化是常量表达式) | 必须是字面类型 (Literal Type) |
    // | ‌典型用途‌ | 避免动态初始化开销，解决初始化顺序不确定性 | 元编程、编译期计算、作为常量使用 |

    // 全局计数器，需要在程序启动前初始化为 0，但后续需要修改
    constinit int global_counter = 0;

    // constexpr 变量必须不可变
    constexpr int max_size = 100;

    void increment() {
        global_counter++; // OK: constinit 允许修改
        // max_size++;    // ERROR: constexpr 变量不可修改
    }
    void my_function() {
        // 每次线程首次进入时，无需动态初始化，直接使用静态初始化的值
        constinit thread_local int tls_counter = 0;
        tls_counter++;
    }
    int get_runtime_val() {
        return 42;
    }
    // constinit int x = get_runtime_val(); // ERROR: 函数调用不是常量表达式

    constexpr int get_runtime_val2() {
        return 42;
    }
    constinit int x2 = get_runtime_val2(); // ok: 函数调用是常量表达式

    consteval int get_runtime_val3() {
        return 42;
    }
    constinit int x3 = get_runtime_val3(); // ok: 函数调用是常量表达式

    int test() {
        std::cout << global_counter << std::endl;
        return 0;
    }
} // namespace ns1
namespace ns2 {
    template <typename T>
    class LuckyNum {
    public:
        inline static constinit int num{ 66 };
        inline static int num2{ 66 }; // ok
        inline static constexpr int num3{ 66 }; // ok
    };
    consteval int factorial(int n) {
        // constinit consteval int factorial(int n) { // error C2216: "constinit"不能和"consteval"一起使用
        // constinit constexpr int factorial2(int n) {
        return n == 0 ? 1 : n * factorial(n - 1);
    }
    constinit int arr1[]{ 1, 2, 3, factorial(4) };
    constexpr int arr2[]{ 1, 2, 3, factorial(4) };
    // constinit constexpr int arr3[] = { 1, 2, 3, factorial(4) }; // error C2216: "constinit"不能和"constexpr"一起使用
    const constinit int arr4[]{ 1, 2, 3, factorial(4) };

    const char* gg() {
        return "dynamic initialization";
    }
    constexpr const char* ff(bool p) {
        return p ? "const initializer" : gg();
    }
    constinit const char* c = ff(true); // ok
    // constinit const char* d = ff(false);// ERROR: 'gg' is not constexpr, so 'd' cannot be evaluated at compile-time

    void test() {
        LuckyNum<int> num1{};
        LuckyNum<std::string> num2;
        std::cout << "num1 value: " << num1.num << std::endl;
        std::cout << "num2 value: " << num2.num << std::endl;

        std::cout << "arr1[3]: " << arr1[3] << std::endl;
        std::cout << "arr2[3]: " << arr2[3] << std::endl;
    }
} // namespace ns2
int main() {
    ns1::test();
    ns2::test();W
}

// 总结
// 如果你需要一个‌全局或静态变量‌，希望它‌在程序启动前就初始化好‌，并且‌避免动态初始化的开销和顺序风险‌，请使用
// constinit。 如果你需要一个‌编译期常量‌，用于模板参数、数组大小或编译期计算，请使用 constexpr。 constinit 是 C++20
// 中用于提升程序启动性能和初始化确定性的重要工具，特别是在嵌入式系统、高性能服务器和大型模块化项目中。