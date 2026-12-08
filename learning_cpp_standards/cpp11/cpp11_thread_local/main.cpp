// https://laomeng.net/lesson/104255/
// C++ 线程局部存储（TLS）
#include <iostream>
#include <memory>
#include <mutex>
#include <thread>
#include <sstream>
// 简单总结一下，在 C++ 中：
//  如果需要定义函数级别的私有变量，使用普通局部变量
//  如果需要定义函数级别的共享变量，使用静态局部变量
//  如果需要定义程序级别的共享变量，可以使用全部变量
//  如果需要定义线程级别的私有变量，可以使用线程局部存储

namespace ns_before_cpp11 {
// 1. 问题场景
// 假设在多线程场景下，我们需要创建两个线程来执行 worker 任务，并在 worker 中需要多次调用 log
// 函数打印日志，我们希望每个线程打印的日志都有独立编号。例如，线程一打印的日志以 [线程一]
// 为标识，有 log#1、log#2 等编号；线程二打印的日志以 [线程二] 为标识，也有对应的 log#1、log#2
// 等编号 。
// 注意：在这个场景中，要求为每个线程分配一个具备线程私有、与线程生命周期同步的变量，专门用于记录该线程的日志编号。

// 线程锁，用于同步变量和标准输出
std::mutex lock;
// 普通全局变量
int global_counter = 0;
// 静态局部变量
static int static_global_counter = 0;

void log(const std::string &thread_name, const std::string &log_message) {
    // 静态局部变量
    static int static_counter = 0;
    // 普通局部变量
    int counter = 0;

    std::lock_guard<std::mutex> guard{ lock };
    ++counter;
    static_counter++;
    global_counter++;
    static_global_counter++;
    std::cout << "[" << thread_name << "] log#" << ": " << log_message;
    std::cout << counter << ", " << static_counter << ", " << global_counter << ", "
              << static_global_counter;
    std::cout << std::endl;
}

void worker(const std::string &thread_name) {
    log(thread_name, "数据开始处理");
    log(thread_name, "数据开始处理");
    log(thread_name, "数据开始处理");
}
void test() {
    std::thread t1{ worker, "线程一" };
    std::thread t2{ worker, "线程二" };

    t1.join();
    t2.join();
}
} // namespace ns_before_cpp11
namespace ns_after_cpp11 {
// 为了解决这个问题，我们可以使用 C++11 中引入的 thread_local
// 关键字，它可以用于定义线程私有、与线程生命周期同步的变量。我们把程序修改如下：
// 线程锁，用于同步变量和标准输出
std::mutex lock;
// 线程局部变量
thread_local int counter = 0;

void log(const std::string &thread_name, const std::string &log_message) {
    ++counter;
    auto counter_ptr = &counter;
    std::lock_guard<std::mutex> guard(lock);
    std::cout << thread_name << "地址: " << counter_ptr << std::endl;
    std::cout << "[" << thread_name << "] log#" << counter << ": " << log_message << std::endl;
}

void worker(const std::string &thread_name) {
    log(thread_name, "数据开始处理");
    log(thread_name, "数据开始处理");
    log(thread_name, "数据开始处理");
}
void test() {
    std::thread t1{ worker, "线程一" };
    std::thread t2{ worker, "线程二" };

    t1.join();
    t2.join();
}
} // namespace ns_after_cpp11

namespace ns1 {
// 全局
// 其他 cpp 文件可以访问
thread_local int a = 10;
// 只能当前 cpp 文件可以访问
static thread_local int b = 20;

// 类内
// 1. 必须定义为静态成员（static thread_local）
// 2. 只能类内声明，类外定义
class Demo {
public:
    // 以下定义方式无效
    // thread_local int c;
    static thread_local int c; // 仅声明，定义需要在外部
};

// 必须在类外部定义：
thread_local int Demo::c = 30;

void test() {
    // 局部
    // 下面两种写法等价
    thread_local int d = 40;
    static thread_local int e = 50;

    std::cout << a << std::endl;
    std::cout << b << std::endl;
    std::cout << Demo::c << std::endl;
    std::cout << d << std::endl;
    std::cout << e << std::endl;
}
} // namespace ns1
namespace ns2 {
// 1. 基本类型
thread_local int number = 100;
void test01() {
    std::cout << number << std::endl;
}
// 2. 类对象
struct Demo {
    const int value = 100;
};
thread_local Demo t_demo;
void test02() {
    std::cout << t_demo.value << std::endl;
}
// 3. 指针类型
thread_local Demo *p_demo = nullptr;
void test03() {
    if (nullptr == p_demo) {
        p_demo = new Demo;
    }
    std::cout << p_demo->value << std::endl;
    if (p_demo != nullptr) {
        delete p_demo;
        p_demo = nullptr;
    }
}
// 4. 智能指针
thread_local std::unique_ptr<Demo> s_demo;
void test04() {
    if (!s_demo) {
        s_demo = std::unique_ptr<Demo>(new Demo{});
    }
    std::cout << "test04();" << s_demo->value << std::endl;
}
// 4. 引用类型（不建议）
Demo demo;
thread_local Demo &r_demo = demo;
void worker() {
    std::stringstream ss;
    ss << std::this_thread::get_id() << ";" << r_demo.value << std::endl;
    std::cout << ss.str();
}
void test05() {
    std::thread t1(worker);
    std::thread t2(worker);
    t1.join();
    t2.join();
}
} // namespace ns2

namespace ns3 {
// 3. 生命周期
// 当定义普通全局、静态全局、类静态成员的 thread_local 变量时：

// MSVC 会为每个线程创建一份 thread_local
// 变量（即使该线程从未使用过这些变量），在线程结束时调用其析构函数
// GCC 会采用延迟初始化策略，只有当某个线程第一次访问 thread_local
// 变量时，才会为其分配并初始化该变量。线程结束时会自动调用析构函数，但仅针对被初始化过的变量。
struct Demo {
    Demo() {
        std::cout << std::this_thread::get_id() << " Demo 构造函数" << std::endl;
    }
    ~Demo() {
        std::cout << std::this_thread::get_id() << " Demo 析构函数" << std::endl;
    }
    void print_demo() {
        std::cout << std::this_thread::get_id() << " print demo" << std::endl;
    }
};

// 类静态成员 thread_local 变量
struct MyClass {
    static thread_local Demo demo;
};
thread_local Demo MyClass::demo;
// // 全局普通 thread_local 变量
// thread_local Demo demo2;
// // 全局静态 thread_local 变量
// static thread_local Demo demo3;
void worker() {
    std::cout << std::this_thread::get_id() << " 开始" << std::endl;
    MyClass::demo.print_demo();
    // demo2.print_demo();
    // demo3.print_demo();
    std::cout << std::this_thread::get_id() << " 结束" << std::endl;
}
void test() {
    std::thread t1(worker);
    std::thread t2(worker);
    t1.join();
    t2.join();
    std::cout << "worker 全部结束" << std::endl;
}

} // namespace ns3
int main() {
    ns_before_cpp11::test();
    std::cout << "-------------------" << "\n";
    //     在 C++ 中，对于 counter 变量，我们有四种定义方式：
    // 普通局部变量：线程私有，无法做到与线程生命周期同步
    // 静态局部变量：线程共享，无法做到与线程生命周期同步（生命周期是整个程序运行期间存在）
    // 普通全局变量：线程共享，无法做到与线程生命周期同步（生命周期是整个程序运行期间存在）
    // 静态全局变量：线程共享，无法做到与线程生命周期同步（生命周期是整个程序运行期间存在）
    // 最终，我们发现这四种方式都无法满足多线程编程场景下，对 counter 变量的要求
    // 程序输出结果：
    // [线程一] log#: 数据开始处理1, 1, 1, 1
    // [线程一] log#: 数据开始处理1, 2, 2, 2
    // [线程一] log#: 数据开始处理1, 3, 3, 3
    // [线程二] log#: 数据开始处理1, 4, 4, 4
    // [线程二] log#: 数据开始处理1, 5, 5, 5
    // [线程二] log#: 数据开始处理1, 6, 6, 6

    ns_after_cpp11::test();
    std::cout << "-------------------" << "\n";
    // 线程一地址: 0x18d60d94928
    // [线程一] log#1: 数据开始处理
    // 线程一地址: 0x18d60d94928
    // [线程一] log#2: 数据开始处理
    // 线程一地址: 0x18d60d94928
    // [线程一] log#3: 数据开始处理
    // 线程二地址: 0x18d60d94598
    // [线程二] log#1: 数据开始处理
    // 线程二地址: 0x18d60d94598
    // [线程二] log#2: 数据开始处理
    // 线程二地址: 0x18d60d94598
    // [线程二] log#3: 数据开始处理

    ns1::test();
    std::cout << "-------------------" << "\n";

    ns2::test01();
    ns2::test02();
    ns2::test03();
    ns2::test04();
    ns2::test05();
    std::cout << "-------------------" << "\n";

    ns3::test();
    std::cout << "-------------------" << "\n";
}