#include <iostream>
#include <string>
#include <utility>
// C++20中lambda表达式新增加支持的features
// https://blog.csdn.net/fengbingchun/article/details/141787122

// 1.弃用通过[=]隐式捕获this，应使用[=,this]或[=,*this]显示捕获：
namespace ns1 {
    struct Foo {
        int x{ 1 };
        void print() {
            // auto change1 = [=] { // bad
            auto change1 = [=, this] { // good, this: reference
                this->x = 11;
            };
            change1();
            std::cout << "x: " << x << std::endl;

            auto change2 = [=, *this] { // *this: value
                // this->x =100001; // error C3490: 由于正在通过常量对象访问"x"，因此无法对其进行修改
                auto m = this->x;
                m = 100001;
            };
            change2();
            std::cout << "x: " << x << std::endl; // x: 11
        }
    };

    int test_lambda_20_this() {
        Foo foo;
        std::cout << "x: " << foo.x << std::endl; // x: 1
        foo.print();
        std::cout << "x: " << foo.x << std::endl; // x: 11

        return 0;
    }
} // namespace ns1

// 2.lambda表达式中支持使用模板语法：
namespace ns2 {
    void test_lambda_20_template() {
        auto func = []<typename T>(const T& x, const T& y) {
            return (x + y);
        };
        std::cout << "value: " << func(1, 2) << std::endl; // value: 3
        std::cout << "value: " << func(std::string{ "hello " }, std::string{ "world" }) << std::endl; // value: hello world
    }
}; // namespace ns2

// 3.lambda中支持参数包(parameter pack)：包括按值捕获参数包和按引用捕获参数包
namespace ns3 {
    template <typename... Args>
    auto func1(Args&&... args) {
        return [... args = std::forward<Args>(args)] { // by value
            ((std::cout << args << " "), ...);
            std::cout << std::endl;
        };
    }

    template <typename... Args>
    auto func2(Args&... args) {
        return [&... args = args] { // by reference; only accepts lvalues
            ((std::cout << args << " "), ...);
            std::cout << std::endl;
        };
    }

    void test_lambda_20_parameter_pack() {
        int number = 1;
        std::string message{ "original" };
        auto by_value = func1(number, message);
        auto by_reference = func2(number, message);

        number = 2;
        message = "updated";

        std::cout << "by value: ";
        by_value();
        std::cout << "by reference: ";
        by_reference();
    }
} // namespace ns3

int main() {
    ns1::test_lambda_20_this();
    ns2::test_lambda_20_template();
    ns3::test_lambda_20_parameter_pack();
}