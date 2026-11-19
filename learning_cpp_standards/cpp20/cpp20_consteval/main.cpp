#include <iostream>
// C++20中的consteval说明符
// https://blog.csdn.net/fengbingchun/article/details/140415144

// 在C++20中，立即函数(immediate function)是指每次调用该函数都会直接或间接产生编译时常量表达式(constant
// expression)的函数。这些函数在其返回类型前使用consteval关键字进行声明。
// ‌声明方式‌：只能用于函数或函数模板，不能用于变量或类成员。
// 强制编译期执行‌：调用 consteval函数时，所有实参必须是常量表达式（Constant
// Expressions）。如果传入运行时变量，直接报错。
// ‌无运行期开销‌：因为必须在编译期完成，生成的二进制代码中通常只包含计算后的结果值，没有任何函数调用指令。
// | 特性 | constexpr | consteval |
// | --- | --- | --- |
// | ‌执行时机‌ | 编译期 ‌或‌ 运行期 | ‌仅‌ 编译期 |
// | ‌参数要求‌ | 可以是变量（此时运行期执行） | 必须是常量表达式 |
// | ‌语义意图‌ | “如果可以，请在编译期算” | “必须在编译期算，否则报错” |
// | ‌灵活性‌ | 高，一套代码两用 | 低，专用于编译期逻辑 |
// | ‌典型用途‌ | 通用数学库、容器操作 | 编译期校验、元编程辅助、静态断言 |

// 立即函数是constexpr函数，具体情况取决于其要求。与constexpr相同，consteval说明符隐式内联(inline)。但是，它不能应用于析构函数、分配函数或释放函数(destructors,
// allocation functions, or deallocation functions)。

// 立即函数:

// (1).它一定不是协程(coroutine)。

// (2).其函数体内不能有throw语句。

// (3).除了case和default之外，不能有goto 语句或标签语句(label statement)。

// (4).它的参数以及返回类 型必须是常量类型(literal type)，或者简而言之，可以是编译时可评估的类型(例如，所有可以在constexpr上下文中使用的类型)。

// consteval说明符(specifier)指定某个函数为立即函数，即每次调用该函数都必须产生一个编译时常量。

// consteval说明符将函数或函数模板声明为立即函数，也就是说，对该函数的每个潜在求值(potentially-evaluated)调用都必须(直接或间接)生成编译时常量表达式。

// 为了性能，必须在编译时运行的函数，请使用consteval。

// constexpr与consteval：

// (1).constexpr说明符声明可以在编译时(compile
// time)评估(evaluate)函数或变量的值。此类变量和函数可用于仅允许使用编译时常量表达式的地方。这些函数用于通过在编译时而不是运行时(compile time instead of run
// time)进行计算来提高程序的性能。当多次执行一个程序时，这些函数真的很有用，因为常量表达式在编译期间只会被评估一次。

// (2).在consteval函数中，每次调用该函数都必须直接或间接地产生一个编译时常量表达式。consteval函数与constexpr函数相同，不同之处在于，如果对consteval
// 函数的调用没有计算出编译时常量表达式，则程序会出错，而constexpr函数则不会出错。constexpr指定变量或函数的值可以出现在常量表达式中，它说函数可以出现在常量表达式中，而不是说函数必须如此，而consteval指定函数是立即函数，也就是说，每次调用该函数都必须产生一个编译时常量。

// (3).函数或模板函数声明时指定为了consteval就不能同时再指定为constexpr，并且该函数或模板函数的任何重新声明(redeclarations)也必须指定为consteval。

// (4).类似于constexpr函数，但是带有consteval说明符的函数必须产生一个常量。这些被称为立即函数。

// (5).consteval函数只能调用constexpr函数，而反之则不行。

// (6).consteval：compile-time only；constexpr：compile-time or run-time
namespace ns1 {
    constexpr int fib1(int n) {
        if (n <= 1) {
            return n;
        }
        return fib1(n - 1) + fib1(n - 2);
    }
    consteval int fib(int n) {
        if (n <= 1) {
            return n;
        }
        return fib1(n - 1) + fib1(n - 2);
    }
    consteval int f() {
        return 42;
    }
    consteval auto g() {
        return &f;
    }
    consteval int h(int (*func)() = g()) {
        return func();
    }
    constexpr int r = h();

    void text_consteval() {
        constexpr int v{ 10 };
        constexpr int result = fib(v);
        std::cout << "result: " << result << std::endl;

        int v2{ 10 };
        // fib(v2); // error //  constexpr int fib(int n): ok; consteval int fib(int n): error
        fib1(v2); // ok
    }
} // namespace ns1
namespace ns2 {
    // constexpr: 灵活，可编译期也可运行期
    constexpr int sq_constexpr(int x) {
        return x * x;
    }
    // consteval: 严格，仅编译期
    consteval int sq_consteval(int x) {
        return x * x;
    }
    void test() {
        constexpr int a = 5;
        int b = 10;
        const int c = 11;

        // 1. constexpr 行为
        constexpr int res1 = sq_constexpr(a); // OK: 编译期计算
        int res2 = sq_constexpr(b); // OK: 退化为运行期计算
        constexpr int res3 = sq_constexpr(c); // OK: 编译期计算

        // 2. consteval行为
        constexpr int res4 = sq_consteval(a); // OK: 编译期计算
        // int res5 = sq_consteval(b); // ERROR: b 不是常量表达式，编译失败
        constexpr int res6 = sq_consteval(c); // OK: 编译期计算
    }

    //     A. 编译期校验（Compile-time Validation）
    // 确保输入数据符合特定规则，将错误拦截在编译阶段。
    consteval int check_range(int value) {
        if (value < 0 || value > 100) {
            // 在编译期触发错误，提示用户输入超出范围
            // 注意：consteval 函数中可以使用 throw，但必须在编译期能确定是否抛出
            throw "Value out of range";
        }
        return value;
    }
    // 用法
    constexpr int valid_val = check_range(50); // OK
    // constexpr int invalid_val = check_range(150); // 编译错误

    // B. 生成编译期常量表
    // 用于生成查找表、哈希值或加密密钥，避免运行时计算开销。
    consteval unsigned int hash_string(const char* str) {
        unsigned int hash = 5381;
        while (*str) {
            hash = ((hash << 5) + hash) + *str++;
        }
        return hash;
    }
    // 在编译期生成哈希值
    constexpr unsigned int my_hash = hash_string("Hello World");

    // 不能取地址‌：你不能获取 consteval 函数的指针，因为它不存在于运行期。
    void test_consteval_ptr() {
        // auto ptr = &sq_consteval; // ERROR
    }
} // namespace ns2
int main() {
    ns1::text_consteval();
    ns2::test();
}
// 总结
// 如果你希望一个函数‌既能在编译期用，也能在运行期用‌，请使用 constexpr。
// 如果你希望‌强制‌某个计算必须在编译期完成，并且希望将非编译期调用视为‌设计错误‌，请使用 consteval。