#include <functional>
#include <iostream>
#include <string>
#include <type_traits>
#include <utility>
// C++23中引入的deducing this的使用
// https://blog.csdn.net/fengbingchun/article/details/169651492

namespace {

    //   2.重载，消除代码冗余
    class TestDeduce {
    public:
        TestDeduce() {
            std::cout << "default constructor\n";
        }

        explicit TestDeduce(std::string value) : value_(std::move(value)) {
            std::cout << "value constructor\n";
        }

        TestDeduce(const TestDeduce &other) : value_(other.value_) {
            std::cout << "copy constructor\n";
        }

        TestDeduce(TestDeduce &&other) noexcept : value_(std::move(other.value_)) {
            other.value_.clear();
            std::cout << "move constructor\n";
        }

        TestDeduce &operator=(const TestDeduce &other) {
            if (this != &other) {
                value_ = other.value_;
            }
            std::cout << "copy assignment\n";
            return *this;
        }

        TestDeduce &operator=(TestDeduce &&other) noexcept {
            if (this != &other) {
                value_ = std::move(other.value_);
                other.value_.clear();
            }
            std::cout << "move assignment\n";
            return *this;
        }

        // // 这四个方法使用的是引用限定符重载
        // //  左值限定符 返回内部成员的可修改引用,只允许左值对象调用(&)
        // std::string &get() & {
        //     std::cout << "&" << "\n";
        //     return value_;
        // }
        // // 左值限定符 返回内部成员的只读引用,只允许左值对象调用
        // const std::string &get() const & {
        //     std::cout << "const &" << "\n";
        //     return value_;
        // }
        // // 右值限定符 只允许右值对象调用(&&)
        // std::string&& get() && {
        //     std::cout << "&&" << "\n";
        //     return std::move(value_);
        // }
        // // 右值限定符 只允许右值常量对象调用
        // const std::string&& get() const && {
        //     std::cout << "const &&" << "\n";
        //     return value_;
        // }

        template<typename Self>
        auto &&get(this Self &&self) { // 此一个函数可替代上面4种重载版本
            constexpr bool is_const = std::is_const_v<std::remove_reference_t<Self>>;
            constexpr bool is_lvalue = std::is_lvalue_reference_v<Self>;

            if constexpr (!is_const && is_lvalue) {
                std::cout << "&\n";
            } else if constexpr (is_const && is_lvalue) {
                std::cout << "const &" << "\n";
            } else if constexpr (!is_const && !is_lvalue) {
                std::cout << "&&" << "\n";
            } else if constexpr (is_const && !is_lvalue) {
                std::cout << "const &&" << "\n";
            }
            return std::forward<Self>(self).value_;
        }

        void foo(this TestDeduce const &self, int i) {
            std::cout << "foo(i=" << i << "): value = " << self.value_ << '\n';
        }

        void bar(this TestDeduce self, int i) {
            std::cout << "bar(i=" << i << "): received value = " << self.value_ << '\n';
            self.value_ = "changed inside bar";
            std::cout << "bar local copy changed to: " << self.value_ << '\n';
        }

    private:
        std::string value_{ "hello" };
    };

    void print_value(const char *label, const TestDeduce &object) {
        const std::string &value = object.get();
        std::cout << label << value << '\n';
    }

    // 方法	            可调用的对象	返回类型	用途
    // get() &	        非 const 左值	std::string&	可通过返回值修改对象里的字符串
    // get() const &	const 左值	    const std::string&	只读访问，不复制字符串
    // get() &&	非 const 右值	        std::string&&	保留右值属性，便于后续移动字符串
    // get() const &&	const 右值	    const std::string&&	const 右值访问；由于结果仍是
    // const，通常无法从中移动字符串
    void test_deducing_this() {
        std::cout << "1. non-const lvalue:\n";
        TestDeduce value;
        std::string &mutable_result = value.get();
        mutable_result = "modified";
        std::cout << "value: " << mutable_result << "\n\n";

        std::cout << "2. const lvalue:\n";
        const TestDeduce const_value;
        const std::string &const_result = const_value.get();
        std::cout << "value: " << const_result << "\n\n";

        std::cout << "3. non-const rvalue:\n";
        std::cout << "returned value follows:\n";
        auto get3 = TestDeduce{}.get();
        std::cout << "moved string: " << get3 << "\n\n";

        std::cout << "4. const rvalue:\n";
        std::cout << "returned value follows:\n";
        auto get4 = std::move(const_value).get();
        std::cout << "copied string: " << get4 << '\n';

        auto get5 = const_value.get();
        std::cout << "get5" << get5 << "\n";
    }

    void test_special_members() {
        std::cout << "\n=== std::move 本身只转换值类别 ===\n";
        TestDeduce cast_only("cast only");
        TestDeduce &&cast_reference = std::move(cast_only);
        (void)cast_reference;
        print_value("绑定右值引用后，源对象仍是: ", cast_only);

        std::cout << "\n=== 拷贝构造函数 ===\n";
        TestDeduce copy_source("copy source");
        TestDeduce copied(copy_source);
        print_value("拷贝后源对象: ", copy_source);
        print_value("拷贝构造结果: ", copied);

        std::cout << "\n=== 移动构造函数 ===\n";
        TestDeduce move_source("move source");
        TestDeduce moved(std::move(move_source));
        print_value("移动构造后源对象: ", move_source);
        print_value("移动构造结果: ", moved);

        std::cout << "\n=== 拷贝赋值运算符 ===\n";
        TestDeduce copy_target("old copy target");
        copy_target = copied;
        print_value("拷贝赋值结果: ", copy_target);
        print_value("拷贝赋值源对象: ", copied);

        std::cout << "\n=== 移动赋值运算符 ===\n";
        TestDeduce move_assignment_source("move assignment source");
        TestDeduce move_target("old move target");
        move_target = std::move(move_assignment_source);
        print_value("移动赋值后源对象: ", move_assignment_source);
        print_value("移动赋值结果: ", move_target);
    }

    void test_explicit_object_parameters() {
        std::cout << "\n=== 显式对象参数：const 引用与按值传递 ===\n";
        TestDeduce original("original");

        std::cout << "\n调用 foo：\n";
        original.foo(1);
        TestDeduce("foo temporary").foo(2);

        std::cout << "\n调用 bar（左值，发生拷贝）：\n";
        original.bar(3);
        print_value("bar 调用后原对象仍是: ", original);

        const TestDeduce const_source("const source");
        std::cout << "\n调用 foo（const 左值，不拷贝）：\n";
        const_source.foo(4);
        std::cout << "\n调用 bar（const 左值，发生拷贝）：\n";
        const_source.bar(5);
        print_value("bar 调用后 const 原对象仍是: ", const_source);

        std::cout << "\n调用 bar（右值，发生移动）：\n";
        TestDeduce move_source("move source");
        std::move(move_source).bar(6);
        print_value("bar 移动调用后源对象是: ", move_source);
    }
    int test_deducing_this2() {
        // overload
        TestDeduce p;
        const TestDeduce cp;

        p.get() = "world"; // &
        p.get(); // &
        cp.get(); // const&

        std::move(p).get(); // &&
        TestDeduce{}.get(); // &&
        std::move(cp).get(); // const&&
        // const TestDeduce{}.get(); // const&&

        return 0;
    }

    //       1.递归lambda
    void test_recursion_lambda() {
        std::function<int(int)> fib1 = [&](int n) {
            if (n <= 1) {
                return n;
            }
            return fib1(n - 1) + fib1(n - 2);
        };
        auto fib2 = [](this auto &&self, int n) {
            if (n <= 1) {
                return n;
            }
            return self(n - 1) + self(n - 2);
        };

        std::cout << "fib1: " << fib1(10) << "; fib2: " << fib2(10)
                  << std::endl; // fib1: 55; fib2: 55
    }
} // namespace

namespace {
    // 一、 为什么会陷入“重载地狱”？
    // 在传统的 C++ 中，成员函数通过隐式的 this
    // 指针访问对象。如果我们要让一个类的成员函数完美支持所有可能的调用状态（组合 const/非
    // const，左值/右值），我们需要编写多达四个重载版本：
    class Data {
        std::string value;

    public:
        // 为了支持完美的组合调用，你不得不写四遍！
        std::string &get() & {
            return value;
        }
        const std::string &get() const & {
            return value;
        }
        std::string &&get() && {
            return std::move(value);
        }
        const std::string &&get() const && {
            return std::move(value);
        } // 极少用到但语法上存在
    };
    // 二、 Deducing this：规则的改变者
    // “Deducing this” 彻底打破了隐式 this
    // 指针的束缚。它允许我们在成员函数的第一个参数位置，显式地声明一个对象形参，并使用 this
    // 关键字进行修饰。这使得成员函数不再依赖隐式机制，而是通过模板推导来自动匹配调用对象的各种限定符。
    // 优雅的统一重构方案
    // 利用 Deducing this，上面冗长的四个重载可以完美缩减为唯一一个模板函数：
    class Data2 {
    private:
        std::string value;

    public:
        template<typename Self>
        auto &&get(this Self &&self) {
            return std::forward<Self>(self).value;
        }
    };

    //     三、 进阶：在同一个模板中优雅地分流处理 & 与 &&
    // 很多开发者在看到模板合并后会产生疑问：“如果我的类在处理左值（&）和右值（&&）时需要执行不同的核心业务逻辑，合并成一个函数后该如何区分处理呢？”

    // 在传统的模板方法中，你可能不得不再次求助于 SFINAE 或繁琐的函数重载。而在 Deducing this
    // 的世界里，这一切变得极其直观：利用 if constexpr 结合 Self 类型信息。

    // 当参数声明为 this Self&& self 时，Self 类型的推导严格遵循万能引用（Forwarding
    // Reference）的规则：

    // 如果调用对象是左值：Self 会被推导为左值引用类型（如 T& 或 const T&）。
    // 如果调用对象是右值：Self 会被推导为非引用类型（如 T 或 const T）。
    struct AdvanceData {
        int value = 42;
        template<typename Self>
        // 基于这个特性，我们可以直接在函数内部进行精准的逻辑分流：
        void process(this Self &&self) {
            // 判断 Self 是否为左值引用
            constexpr bool is_lr = std::is_lvalue_reference_v<Self>;
            constexpr bool is_rr = std::is_rvalue_reference_v<Self>;
            if constexpr (is_lr) {
                // 处理左值情况 (例如：obj.process())
                std::cout << "Handling L-value reference. Value: " << self.value << std::endl;
                // 这里可以安全地对 self.value 进行持久化修改
            } else if constexpr (is_rr) {
                // 处理右值情况 (例如：AdvancedData().process() 或 std::move(obj).process())
                std::cout << "Handling R-value reference. Moving value: " << std::move(self).value
                          << std::endl;
                // 这里可以执行资源窃取（Move）或消耗性操作
            }
        }
        //         更精细的控制：捕获 const 与 volatile
        // 如果你还需要进一步区分调用对象是否被 const 修饰，可以结合 std::remove_reference_t
        // 来提取原始类型并进行判断：
        template<typename Self>
        void advanced_process(this Self &&self) {
            constexpr bool is_const = std::is_const_v<std::remove_reference_t<Self>>;
            if constexpr (is_const) {
                // 专门处理 const 对象（无论左值右值）
                std::cout << "Read-only access" << std::endl;
            } else {
                // 处理非 const 对象
                std::cout << "Writeable access" << std::endl;
            }
        }
    };

    //     四、 彻底解放 CRTP（奇异递归模板模式）
    // CRTP 曾经是 C++
    // 中实现静态多态（编译期多态）的经典手段，常用于接口定义、基类拓展等场景。但传统的 CRTP
    // 语法极其晦涩，基类必须知晓派生类的模板参数，调用时还要进行痛苦的 static_cast。

    // 利用 Deducing this，self 本身就变成了一个“智能的
    // this”。它不仅能推导自身的限定符，还能直接推导其所属的真实派生类类型！
    namespace before_cpp23 {
        struct Base {
            virtual void do_something() = 0;
            void execute() {
                do_something();
            }
        };
        struct Derived : public Base {
            void do_something() override {
                std::cout << "Derived implementation executed!" << std::endl;
            }
        };
        void test() {
            Derived d;
            d.execute(); // 完美运行，语义极其清晰
        }
    } // namespace before_cpp23
    namespace after_cpp23 {
        struct Base {
            template<typename Self>
            void execute(this Self &&self) {
                // self 会在编译期自动推导为实际的派生类类型
                // 无需复杂的强制类型转换，直接调用派生类的方法！
                self.do_something();
            }
        };
        struct Derived : public Base {
            void do_something() {
                std::cout << "Derived implementation executed!" << std::endl;
            }
        };
        void test() {
            Derived d;
            d.execute(); // 完美运行，语义极其清晰
        }
    } // namespace after_cpp23

} // namespace
int main() {
    std::cout << "---------" << "\n";
    test_deducing_this();
    std::cout << "---------" << "\n";
    test_special_members();
    std::cout << "---------" << "\n";
    test_deducing_this2();
    std::cout << "---------" << "\n";
    test_explicit_object_parameters();
    std::cout << "---------" << "\n";
    test_recursion_lambda();
    std::cout << "---------" << "\n";
    before_cpp23::test();
    std::cout << "---------" << "\n";
    after_cpp23::test();
}

//五、 核心进化对比
// 维度	传统 this 机制	C++23 Deducing this 机制
// 重载复杂度	需要为不同 cv-ref 限定符编写多达 2~4 个重载	一个模板函数即可涵盖所有限定符情况
// 逻辑聚合度	逻辑分散在多个重载中，易产生冗余或依赖 const_cast	核心逻辑聚合在单一函数内，利用 if constexpr 精细分流
// 链式调用与转发	处理左/右值引用限定时的级联转发异常繁琐	轻松配合 std::forward<Self> 保持最完美的转发性质
// CRTP 语法	基类必须带模板参数，内部充斥 static_cast<Derived*>(this)	基类无需感知派生类，直接通过 self 动态匹配，符合直觉
