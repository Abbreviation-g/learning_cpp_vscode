#pragma once
#include <concepts>
#include <cstddef>
#include <iostream>
#include <type_traits>
#include <unordered_set>
#include <utility>

// concept 是bool类型的编译期常量

namespace before_cpp20 {
    template <typename T>
    constexpr bool small_type = sizeof(T) < sizeof(void*);

    template <typename T>
    std::enable_if_t<small_type<T>, void> f(T t) {}

    template <typename T>
    std::conditional_t<small_type<T>, void, void*> f2(T) {
        if constexpr (small_type<T>) {
            return;
        } else {
            return nullptr;
        }
    }

    inline void demo_concept() {
        f(100);
        // f(100LL); //ERROR

        std::unordered_set<int> s{};
        // f(s);// error
    }
} // namespace before_cpp20

namespace after_cpp20 {
    template <typename T>
    constexpr bool small_type = sizeof(T) < sizeof(void*);

    template <typename T>
        requires false
    void f2(T t) {}

    template <typename T>
        requires small_type<T>
    void f(T t) {}

    template <typename T>
        requires std::is_trivial_v<T>
    void f3(T t) {}

    //  什么是“平凡类型”（Trivial Type）？
    // 一个类型 T 是平凡类型，当且仅当它满足以下所有条件：

    // ‌平凡可复制（Trivially Copyable）‌：
    // 拥有平凡的拷贝构造函数、移动构造函数、拷贝赋值运算符、移动赋值运算符。
    // 拥有平凡的析构函数。
    // 至少有一个平凡的默认构造函数（或者是被删除的默认构造函数，但类是聚合体等特殊情况，具体规则较复杂，通常指编译器生成的默认行为）。
    // ‌平凡默认构造（Trivially Default Constructible）‌：
    // 拥有平凡的默认构造函数。这意味着默认构造函数不执行任何用户定义的逻辑，只是简单地初始化内存（对于非类成员）或递归调用成员的默认构造函数。
    // ‌简单来说‌，平凡类型是可以安全地通过 memcpy
    // 进行复制、初始化和销毁的类型，且不需要运行任何构造函数或析构函数代码。常见的平凡类型包括：

    // 标量类型（int, float, double, 指针等）。
    // 平凡类（没有虚函数、没有虚基类、所有非静态成员都是平凡类型、没有用户定义的构造/析构/赋值操作符的类）。
    // 上述类型的数组。
    struct TrivialStruct {
        int x;
        double y;
        // 编译器生成的默认构造、拷贝、析构都是平凡的
    };

    struct NonTrivialStruct {
        int x;
        NonTrivialStruct() : x(0) {} // 用户定义的构造函数，导致非平凡
    };

    template <typename T>
        requires small_type<T> && std::is_trivial_v<T>
    void f4(T t) {}

    template <typename T>
        requires requires {
            std::is_trivial_v<T>;
            sizeof(T) < sizeof(void*);
        }
    void f5(T t) {}

    template <typename T>
        requires requires {
            std::is_trivial_v<T>;
            sizeof(T) < sizeof(void*);
        } || requires { std::is_integral_v<T>; }
    void f6(T t) {}

    // 把concept单独抽出来
    template <typename T>
    concept CouldCopy = requires {
        std::is_trivial_v<T>;
        sizeof(T) < sizeof(void*);
    };
    template <typename T>
        requires CouldCopy<T>
    void f7(T t) {}
    template <typename T>
        requires requires {
            requires CouldCopy<T>;
            std::is_pod_v<T>;
        }
    void f8(T t) {}
    template <typename T>
    concept NewCouldCopy = requires {
        requires CouldCopy<T>;
        std::is_pod_v<T>;
    };
    template <typename T>
        requires NewCouldCopy<T>
    void f9(T t) {}

    inline void demo() {
        // f2(1); // error
        f(100);
        // f(100LL);// ERROR // Because 'small_type<long long>' evaluated to false

        f3(100);
        f3(TrivialStruct{});
        // f3(NonTrivialStruct{}); // error//Because 'std::is_trivial_v<NonTrivialStruct>' evaluated to false

        f4(100);
        // f4(TrivialStruct{}); // error
    }
} // namespace after_cpp20

namespace after_cpp20_concept2 {
    struct Test1 {
        int i;
    };
    struct Test2 {
        void f() {
            std::cout << "Test2::void f()" << std::endl;
        }
        void f() const {
            std::cout << "Test2::void f() const" << std::endl;
        }
    };
    struct Test3 {};
    struct Test4 {
        int f() {
            std::cout << "Test4::int f()" << std::endl;
            return 0;
        }
        int f() const {
            std::cout << "Test4::int f() const" << std::endl;
            return 1;
        }
    };
    struct Test5 {
        int f(int i) {
            std::cout << "Test5::int f(int i)" << std::endl;
            return 0 + i;
        }
        int f(int i) const {
            std::cout << "Test5::int f(int i) const" << std::endl;
            return 1 + i;
        }
    };
    struct Test6 {
    public:
        int i;
    };
    struct Test7 {
    public:
        int i;
        int f(int i) {
            std::cout << "Test7::int f(int i)" << std::endl;
            return 0 + i;
        }
    };
    struct Test8 {
    private:
        int i;

    public:
        Test8(int ii) : i(ii) {}
        int f(int i) {
            std::cout << "Test7::int f(int i)" << std::endl;
            return 0 + i;
        }
    };

    template <typename T>
    void func(const T& t) {
        std::cout << "void func(const T& t)" << "\n";
        t.f();
    }
    template <typename T>
    void func(T& t) {
        std::cout << "void func(T& t)" << "\n";
        t.f();
    }

    // std::declval<T>().f()：构造一个仅用于类型检查的表达式；它出现在 decltype 中，不会在运行时实际调用。
    // decltype(...)：取得该调用表达式的类型。
    // std::void_t<...>：只要表达式有效，就把结果类型映射为 void。
    // std::is_void_v<...>：检查映射后的类型是否为 void。
    template <typename T>
    constexpr bool HasMemberF = std::is_void_v<std::void_t<decltype(std::declval<T>().f())>>;
    template <typename T>
        requires HasMemberF<T>
    void // CPP20
    // std::enable_if_t<HasMemberF<T>,void> // CPP17
    func2(const T& t) {
        std::cout << "void func2(const T& t)" << "\n";
        t.f();
    }

    template <typename T>
    concept HasMemberF_2 = requires(T t) {
        t.f(); //
    };
    template <typename T>
        requires HasMemberF_2<T>
    void func3(const T& t) {
        std::cout << "void func3(const T& t)" << "\n";
        t.f();
    }

    // cpp17
    template <typename T>
    constexpr bool HasMemberIntF = std::is_same_v<decltype(std::declval<T>().f()), int>;
    template <typename T>
        requires HasMemberIntF<T>
    void func4(const T& t) {
        int result = t.f();
        std::cout << "void func4(const T& t): " << result << "\n";
    }

    // cpp20
    template <typename T>
    concept HasMemberIntF_2 = requires(T t) {
        sizeof(T) <= 16;
        { t.f() } -> std::same_as<int>; // 判断f函数返回值为int // 相当于same_as<int, decltype(t.f())>;
    };
    // same_as的原理
    // template <typename T1, typename T2>
    // concept SameAs = std::is_same_v<T1, T2>;

    template <typename T>
        requires HasMemberIntF_2<T>
    void func5(const T& t) {
        int result = t.f();
        std::cout << "void func5(const T& t): " << result << "\n";
    }

    template <typename T>
    concept HasMemberIntFWithArgument = requires(T& t) {
        { t.f(1) } -> std::same_as<int>; // 对函数参数和函数返回值进行约束
    };
    template <typename T>
        requires HasMemberIntFWithArgument<T>
    void func6(T& t) {
        int result = t.f(1);
        std::cout << "void func6(T& t): " << result << "\n";
    }

    template <typename T>
    concept HasIntConvertibleMemberI = requires(T& t) {
        { t.i } -> std::convertible_to<int>; // 对T类型的成员类型进行约束
    };
    template <typename T>
        requires HasIntConvertibleMemberI<T>
    void func7(T& t) {
        int result = t.i;
        std::cout << "void func7(T& t): t.i=" << result << "\n";
    }

    // 对模板类型约束的简化写法
    void func8(HasIntConvertibleMemberI auto t) {
        int result = t.i;
        std::cout << "void func8(T t): t.i=" << result << "\n";
    }

    // 多个concept 的简化写法
    void func9(HasIntConvertibleMemberI auto t)
        requires HasMemberIntFWithArgument<decltype(t)>
    {
        int result = t.i;
        std::cout << "void func9(T t): t.i=" << result << "\n";
        int result2 = t.f(result);
        std::cout << "void func9(T t): t.f(result)=" << result2 << "\n";
    }

    // 多个concept合成为一个
    template <typename T>
        requires HasIntConvertibleMemberI<T> && HasMemberIntFWithArgument<T>
    void func10(T& t) {
        int result = t.i;
        std::cout << "void func10(T& t): t.i=" << result << "\n";
        int result2 = t.f(result);
        std::cout << "void func10(T& t): t.f(result)=" << result2 << "\n";
    }

    // 多个concept合成为一个
    template <typename T>
    concept HasIntMemberAndIntFunc = HasIntConvertibleMemberI<T> && HasMemberIntFWithArgument<T>;
    template <typename T>
        requires HasIntMemberAndIntFunc<T>
    void func11(T& t) {
        int result = t.i;
        std::cout << "void func11(T& t): t.i=" << result << "\n";
        int result2 = t.f(result);
        std::cout << "void func11(T& t): t.f(result)=" << result2 << "\n";
    }

    inline void demo() {
        Test1 t1{};
        Test2 t2{};
        Test3 t3{};
        Test4 t4{};
        Test5 t5{};
        // func(t1) ; // error
        func(t2); // void func(T& t) Test2::void f()
        func(static_cast<const Test2&>(t2)); // void func(const T& t) Test2::void f() const
        // func(t3); // ERROR
        func(t4);
        // func(t5); // ERROR

        // func2(t1); // ERROR
        func2(t2);
        // func2(t3); // ERROR
        func2(t4);
        // func2(t5);// ERROR

        // func3(t1); // ERROR
        func3(t2);
        // func3(t3); // ERROR
        func3(t4);
        // func3(t5); // error

        // func4(t1);// error
        // func4(t2) ; // error
        // func4(t3) ; // error
        func4(t4);
        // func4(t5) ; // error

        // func5(t1);// error
        // func5(t2);// error
        // func5(t3);//error
        func5(t4);
        // func5(t5);// error

        // func6(t1); // error
        // func6(t2);// error
        // func6(t3);//error
        // func6(t4);// error
        func6(t5);

        Test6 t6{ 10086 };
        func7(t1);
        // func7(t2); // error
        // func7(t3); // error
        // func7(t4); // error
        // func7(t5); // error
        func7(t6);

        func8(t1);
        // func8(t2); // error
        // func8(t3); // error
        // func8(t4); // error
        // func8(t5); // error
        func8(t6);

        Test7 t7{ 10086 };
        Test8 t8{ 10086 };
        func9(t7);
        func10(t7);
        func11(t7);

        // func9(t8);// error
        // func10(t8);// error
        // func11(t8); // error
    }
} // namespace after_cpp20_concept2

namespace after_cpp20_concept3 {
    // 去除表达式类型上的引用和 cv 限定，再判断其是否为无符号整型。
    // 例如，t.i 是左值表达式，其类型为 unsigned int&。
    template <typename T>
    concept UnsignedIntegralExpression = std::unsigned_integral<std::remove_cvref_t<T>>;

    // 要求 T 是平凡类，并具有非静态无符号整型成员 i 和返回 std::size_t 的无参 size()。
    template <typename T>
    concept TrivialClassWithUnsignedIMemberAndSize =
        std::is_class_v<T> && std::is_trivial_v<T> && requires(T& t) {
            // 取地址后必须是成员对象指针，以排除 static 数据成员。
            requires std::is_member_object_pointer_v<decltype(&T::i)>;
            { t.i } -> UnsignedIntegralExpression;
            { t.size() } -> std::same_as<std::size_t>;
        };

    struct ValidTrivialUnsignedISize {
        unsigned int i;
        std::size_t size() const { return i; }
    };
    struct SignedIWithSize {
        int i;
        std::size_t size() const { return 0; }
    };
    struct StaticIWithSize {
        static unsigned int i;
        std::size_t size() const { return 0; }
    };
    struct WrongSizeReturnType {
        unsigned int i;
        int size() const { return 0; }
    };
    struct NonTrivialUnsignedISize {
        unsigned int i;
        NonTrivialUnsignedISize() : i(0) {}
        std::size_t size() const { return i; }
    };
    struct SizeRequiresArgument {
        unsigned int i;
        std::size_t size(int) const { return 0; }
    };

    static_assert(TrivialClassWithUnsignedIMemberAndSize<ValidTrivialUnsignedISize>);
    static_assert(!TrivialClassWithUnsignedIMemberAndSize<SignedIWithSize>);
    static_assert(!TrivialClassWithUnsignedIMemberAndSize<StaticIWithSize>);
    static_assert(!TrivialClassWithUnsignedIMemberAndSize<WrongSizeReturnType>);
    static_assert(!TrivialClassWithUnsignedIMemberAndSize<NonTrivialUnsignedISize>);
    static_assert(!TrivialClassWithUnsignedIMemberAndSize<SizeRequiresArgument>);

    // 只有满足 concept 的类型才能进入该函数。
    template <typename T>
        requires TrivialClassWithUnsignedIMemberAndSize<T>
    void print_size_info(T& value) {
        std::cout << "i=" << value.i << ", size()=" << value.size() << "\n";
    }

    // 测试合法类型能够满足约束并调用受约束函数。
    inline void test() {
        ValidTrivialUnsignedISize value{ 42 };
        print_size_info(value);
    }
} // namespace after_cpp20_concept3

extern void test_concepts();