// C++23中头文件stdfloat的使用
// https://blog.csdn.net/fengbingchun/article/details/171927075

// C++
// 23新增了标准头文件<stdfloat>，用于提供固定宽度的浮点类型，包括float16_t、float32_t、float64_t、float128_t和bfloat16_t。由于这些类型是可选的，使用前必须通过特性测试宏检查编译器是否支持，它们不是标准浮点类型的简单替代品。

// 传统C++中常见的浮点类型有float、double 、long
// double，它们的实际存储宽度及精度与平台、编译器实现有关。而C++23的<stdfloat>提供了更明确的浮点位宽类型，例如16位、32位、64位以及可选的128位浮点类型，便于在对内存占用、精度、硬件计算能力有明确要求的场景中使用。

// 固定宽度的浮点类型必须是扩展浮点类型的别名(而非float、double或long
// double)，因此它们不能直接作为标准浮点类型的替代品。
#include <iostream>
#include <stdfloat>
#include <print>

void test_stdfloat() {
#ifdef __STDCPP_FLOAT16_T__
    std::float16_t a = 1.5f16;
    std::println("a: {}, {} bytes", static_cast<long double>(a), sizeof(a));
#endif

#ifdef __STDCPP_FLOAT32_T__
    std::float32_t b = 2.5f32;
    std::println("b: {}, {} bytes", static_cast<long double>(b), sizeof(b));
#endif

#ifdef __STDCPP_FLOAT64_T__
    std::float64_t c = 3.5f64;
    std::println("c: {}, {} bytes", static_cast<long double>(c), sizeof(c));
#endif

#ifdef __STDCPP_FLOAT128_T__
    std::float128_t d = 4.5f128;
    std::println("d: {}, {} bytes", static_cast<long double>(d), sizeof(d));
#endif

#ifdef __STDCPP_BFLOAT16_T__
    std::bfloat16_t e = 5.5bf16;
    std::println("e: {}, {} bytes", static_cast<long double>(e), sizeof(e));
#endif
}
int main() {
    test_stdfloat();
}