#include <chrono>
#include <coroutine>
#include <cstddef>
#include <iostream>
#include <new>
#include <stdexcept>
#include <thread>
#include "fibonacci.hpp"
#include "fibonacci_coroutinue.hpp"
#include "event_loop.hpp"

namespace ns1 {
    struct A {
        A() {
            std::cout << "A(){}" << std::endl;
        }
    };
    A getA() {
        return A{};
    }
    // 1. 问题场景
    // 假设我们要实现一个包含两个任务的程序，我们先看看会遇到什么问题。

    // 任务 A：从网络读取数据
    // 这是一个典型的 IO 操作，需要等待外部网络返回。

    // 任务 B：处理本地业务逻辑
    // 这是纯计算或简单逻辑处理，可以立刻完成。

    // 模拟耗时 I/O
    void read_from_network() {
        std::this_thread::sleep_for(std::chrono::seconds{ 1 });
        std::cout << "网络IO结束" << std::endl;
    }
    // 一个可以立刻完成的任务
    void do_other_work() {
        std::cout << "执行其他任务" << std::endl;
    }
    void test() {
        std::cout << "程序开始" << std::endl;
        // 任务 1：等待外部事件（阻塞）
        read_from_network();
        // 任务 2：本可以马上执行
        do_other_work();
        std::cout << "程序结束" << std::endl;
        getA();
    }

} // namespace ns1

// 一个函数被编译器判定为协程，需同时满足以下两个核心条件：
// 1. 函数内部要求：函数体内部必须显式使用 co_return、co_yield、co_await 中的至少一个协程关键字。
// 2. 返回类型要求：返回类型中必须嵌套定义合法的 promise_type 结构体，缺失会编译报错。

namespace ns2_co_return {
    //     2.3 co_return
    // co_return 可以直接结束协程逻辑、或者返回一个值再结束协程逻辑，当协程逻辑结束后，会自动调用 promise_type::final_suspend 函数 。

    // 注意：协程逻辑结束并不代表协程对象立即销毁，协程对象是否随着协程逻辑结束而销毁是由 final_suspend 的返回值决定。

    // std::suspend_never → 协程立即销毁，资源释放
    // std::suspend_always → 协程挂起，由外部显式调用 destroy() 才销毁
    // 当 co_return 没有返回值时，编译器会调用 `void promise_type::return_void()` 函数来处理返回逻辑，然后执行 final_suspend()
    // 函数，根据其返回值决定协程是否销毁。
    struct CoroRAII {
        struct promise_type {
            // 创建协程操作管理对象
            CoroRAII get_return_object() {
                std::cout << "CoroRAII get_return_object() {}" << std::endl;
                return CoroRAII{ std::coroutine_handle<promise_type>::from_promise(*this) };
            }

            // 决定协程创建后是否马上执行
            // std::suspend_never：不挂起
            // std::suspend_always：挂起
            std::suspend_always initial_suspend() {
                std::cout << "std::suspend_never initial_suspend() {}" << std::endl;
                return {};
            }

            void return_void() {
                std::cout << "协程逻辑执行结束" << std::endl;
            }

            // 协程执行完后是否马上销毁
            // std::suspend_never：不挂起，立即销毁资源
            // std::suspend_always：挂起，不立即销毁，等待外部 destroy 释放资源
            std::suspend_always final_suspend() noexcept {
                std::cout << "std::suspend_always final_suspend() noexcept {}" << std::endl;
                return {};
            }

            // 协程中有未处理的异常时如何处理
            void unhandled_exception() {
                std::cerr << "未处理的异常" << std::endl;
                // std::terminate();
            }
        };
        // 如果模板空白参数，表示handle智能控制协程的创建,销毁和恢复
        std::coroutine_handle<> handle;
        // 构造函数初始化 handle 对象
        explicit CoroRAII(std::coroutine_handle<> handle) {
            this->handle = handle;
            std::cout << "explicit CoroRAII(std::coroutine_handle<> handle) {}" << std::endl;
        }
        // 封装其他 handle 操作
        void resume() {
            if (!handle.done()) {
                handle.resume();
            }
        }
        // 析构函数初始化 handle 对象
        ~CoroRAII() {
            if (handle) {
                handle.destroy();
            }
            std::cout << "~CoroRAII() {}" << std::endl;
        }
    };
    // 暂停: 保存函数状态(局部变量，参数信息，暂停位置)
    // 恢复: 恢复函数状态
    CoroRAII my_coroutine(void) {
        int val = 100;
        std::cout << "协程执行" << std::endl;
        std::cout << "协程执行" << std::endl;

        // co_return 可以直接结束协程逻辑、或者返回一个值再结束协程逻辑，
        // 当协程逻辑结束后，会自动调用 promise_type::final_suspend 函数 。
        co_return;
        // 当 co_return 没有返回值时，编译器会调用 `void promise_type::return_void()` 函数来处理返回逻辑，
        // 然后执行 final_suspend() 函数，根据其返回值决定协程是否销毁。
        std::cout << "协程执行" << std::endl;
    }

    void test() {
        // 普通函数：一旦调用，就会立即执行
        // 协程函数: 一旦调用，会返回协程对象
        CoroRAII coro = my_coroutine();
        coro.resume();

        // 销毁协程，需要手动释放内存
        // c++怕我们忘记释放，要求不能直接使用coroutine_handle对象，而是通过RAII方式去管理，因此不再需要destory()
        // coro.destory();
    }
} // namespace ns2_co_return

namespace ns2_co_return_value {
    //     2.3 co_return
    //     当 co_return 有返回值时，它会将返回值传递到 void promise_type::return_value(T value) 函数中处理，然后执行 final_suspend()
    //     函数，根据其返回值决定协程是否销毁。注意：

    // co_return 返回值需要通过 promise_type 的成员变量存储与获取，建议封装返回值获取接口，避免外部直接操作 handle 和 promise 对象。
    // return_value 和 return_void 互斥，即：协程函数要不有返回值、要不没有返回值
    struct CoroRAII {
        struct promise_type {
            int value;
            // 创建协程操作管理对象
            CoroRAII get_return_object() {
                std::cout << "CoroRAII get_return_object() {}" << std::endl;
                return CoroRAII{ std::coroutine_handle<promise_type>::from_promise(*this) };
            }

            // 决定协程创建后是否马上执行
            // std::suspend_never：不挂起
            // std::suspend_always：挂起
            std::suspend_always initial_suspend() {
                std::cout << "std::suspend_never initial_suspend() {}" << std::endl;
                return {};
            }
            // 2. 存储结果
            void return_value(int value) {
                this->value = value;
                std::cout << "协程逻辑执行结束" << std::endl;
            }

            // 协程执行完后是否马上销毁
            // std::suspend_never：不挂起，立即销毁资源
            // std::suspend_always：挂起，不立即销毁，等待外部 destroy 释放资源
            std::suspend_always final_suspend() noexcept {
                std::cout << "std::suspend_always final_suspend() noexcept {}" << std::endl;
                return {};
            }

            // 协程中有未处理的异常时如何处理
            void unhandled_exception() {
                std::cerr << "未处理的异常" << std::endl;
                // std::terminate();
            }
        };
        // 如果模板空白参数，表示handle智能控制协程的创建,销毁和恢复
        std::coroutine_handle<promise_type> handle;
        // 构造函数初始化 handle 对象
        explicit CoroRAII(std::coroutine_handle<promise_type> handle) {
            this->handle = handle;
            std::cout << "explicit CoroRAII(std::coroutine_handle<> handle) {}" << std::endl;
        }
        // 3. 返回结果
        int value() {
            return handle.promise().value;
        }
        // 封装其他 handle 操作
        void resume() {
            if (!handle.done()) {
                handle.resume();
            }
        }
        // 析构函数初始化 handle 对象
        ~CoroRAII() {
            if (handle) {
                handle.destroy();
            }
            std::cout << "~CoroRAII() {}" << std::endl;
        }
    };
    // 暂停: 保存函数状态(局部变量，参数信息，暂停位置)
    // 恢复: 恢复函数状态
    CoroRAII my_coroutine(void) {
        int val = 100;
        std::cout << "协程执行" << std::endl;
        std::cout << "协程执行" << std::endl;

        // co_return 可以直接结束协程逻辑、或者返回一个值再结束协程逻辑，
        // 当协程逻辑结束后，会自动调用 promise_type::final_suspend 函数 。
        co_return val;
        // 当 co_return 没有返回值时，编译器会调用 `void promise_type::return_void()` 函数来处理返回逻辑，
        // 然后执行 final_suspend() 函数，根据其返回值决定协程是否销毁。
        std::cout << "协程执行" << std::endl;
    }

    void test() {
        // 普通函数：一旦调用，就会立即执行
        // 协程函数: 一旦调用，会返回协程对象
        CoroRAII coro = my_coroutine();
        coro.resume();
        std::cout << "协程的返回值: " << coro.value() << std::endl;
        std::cout << "协程的返回值: " << coro.handle.promise().value << std::endl;

        // 销毁协程，需要手动释放内存
        // c++怕我们忘记释放，要求不能直接使用coroutine_handle对象，而是通过RAII方式去管理，因此不再需要destory()
        // coro.destory();
    }
} // namespace ns2_co_return_value
namespace ns2_co_return_exception {
    //     2.3 co_return
    //     当 co_return 有返回值时，它会将返回值传递到 void promise_type::return_value(T value) 函数中处理，然后执行 final_suspend()
    //     函数，根据其返回值决定协程是否销毁。注意：

    // co_return 返回值需要通过 promise_type 的成员变量存储与获取，建议封装返回值获取接口，避免外部直接操作 handle 和 promise 对象。
    // return_value 和 return_void 互斥，即：协程函数要不有返回值、要不没有返回值
    struct CoroRAII {
        struct promise_type {
            int value;
            // 创建协程操作管理对象
            CoroRAII get_return_object() {
                std::cout << "CoroRAII get_return_object() {}" << std::endl;
                return CoroRAII{ std::coroutine_handle<promise_type>::from_promise(*this) };
            }

            // 决定协程创建后是否马上执行
            // std::suspend_never：不挂起
            // std::suspend_always：挂起
            std::suspend_always initial_suspend() {
                std::cout << "std::suspend_never initial_suspend() {}" << std::endl;
                return {};
            }
            // 2. 存储结果
            void return_value(int value) {
                this->value = value;
                std::cout << "协程逻辑执行结束" << std::endl;
            }

            // 协程执行完后是否马上销毁
            // std::suspend_never：不挂起，立即销毁资源
            // std::suspend_always：挂起，不立即销毁，等待外部 destroy 释放资源
            std::suspend_always final_suspend() noexcept {
                std::cout << "std::suspend_always final_suspend() noexcept {}" << std::endl;
                return {};
            }

            // 协程中有未处理的异常时如何处理
            void unhandled_exception() {
                std::cerr << "未处理的异常" << std::endl;
                // std::terminate();
            }
        };
        // 如果模板空白参数，表示handle智能控制协程的创建,销毁和恢复
        std::coroutine_handle<promise_type> handle;
        // 构造函数初始化 handle 对象
        explicit CoroRAII(std::coroutine_handle<promise_type> handle) {
            this->handle = handle;
            std::cout << "explicit CoroRAII(std::coroutine_handle<> handle) {}" << std::endl;
        }
        // 3. 返回结果
        int value() {
            return handle.promise().value;
        }
        // 封装其他 handle 操作
        void resume() {
            if (!handle.done()) {
                handle.resume();
            }
        }
        // 析构函数初始化 handle 对象
        ~CoroRAII() {
            if (handle) {
                handle.destroy();
            }
            std::cout << "~CoroRAII() {}" << std::endl;
        }
    };
    // 暂停: 保存函数状态(局部变量，参数信息，暂停位置)
    // 恢复: 恢复函数状态
    CoroRAII my_coroutine(void) {
        int val = 100;
        std::cout << "协程执行" << std::endl;
        throw std::runtime_error{ "不知道发生了什么异常" };
        std::cout << "协程执行" << std::endl;

        // co_return 可以直接结束协程逻辑、或者返回一个值再结束协程逻辑，
        // 当协程逻辑结束后，会自动调用 promise_type::final_suspend 函数 。
        co_return val;
        // 当 co_return 没有返回值时，编译器会调用 `void promise_type::return_void()` 函数来处理返回逻辑，
        // 然后执行 final_suspend() 函数，根据其返回值决定协程是否销毁。
        std::cout << "协程执行" << std::endl;
    }

    void test() {
        // 普通函数：一旦调用，就会立即执行
        // 协程函数: 一旦调用，会返回协程对象
        CoroRAII coro = my_coroutine();
        coro.resume();
        std::cout << "协程的返回值: " << coro.value() << std::endl;
        std::cout << "协程的返回值: " << coro.handle.promise().value << std::endl;

        // 销毁协程，需要手动释放内存
        // c++怕我们忘记释放，要求不能直接使用coroutine_handle对象，而是通过RAII方式去管理，因此不再需要destory()
        // coro.destory();
    }
} // namespace ns2_co_return_exception

namespace ns2_co_yeild {
    //     2.4 co_yield
    // 与 co_return 直接终止协程执行不同，co_yield
    // 并不会结束协程，而是先向调用方生成一个中间值，再将自身挂起。
    // 它无需依赖任何外部事件，完全由协程主动触发挂起，后续需等待调用方显式恢复才能继续执行。

    // 具体的执行流程，当协程执行到 co_yield value; 时：
    // 会调用 auto promise_type::yield_value(T value) 函数，其返回值决定协程在 co_yield 后是否立即挂起：

    // std::suspend_always：协程挂起，调用者可以从外部通过 resume() 恢复执行
    // std::suspend_never：协程不挂起，继续执行
    struct CoroManager {
        struct promise_type {
            int value;
            // 创建协程操作管理对象
            CoroManager get_return_object() {
                std::cout << "CoroRAII get_return_object() {}" << std::endl;
                return CoroManager{ std::coroutine_handle<promise_type>::from_promise(*this) };
            }

            // 决定协程创建后是否马上执行
            // std::suspend_never：不挂起
            // std::suspend_always：挂起
            std::suspend_always initial_suspend() {
                std::cout << "std::suspend_never initial_suspend() {}" << std::endl;
                return {};
            }
            // 2. 存储结果
            void return_void() {
                std::cout << "协程逻辑执行结束" << std::endl;
            }

            std::suspend_always yield_value(int value) {
                std::cout << "std::suspend_always yield_value(int value){}" << std::endl;
                this->value = value;
                return {};
            }

            // 协程执行完后是否马上销毁
            // std::suspend_never：不挂起，立即销毁资源
            // std::suspend_always：挂起，不立即销毁，等待外部 destroy 释放资源
            std::suspend_always final_suspend() noexcept {
                std::cout << "std::suspend_always final_suspend() noexcept {}" << std::endl;
                return {};
            }

            // 协程中有未处理的异常时如何处理
            void unhandled_exception() {
                std::cerr << "未处理的异常" << std::endl;
                // std::terminate();
            }
        };
        // 如果模板空白参数，表示handle智能控制协程的创建,销毁和恢复
        std::coroutine_handle<promise_type> handle;
        // 构造函数初始化 handle 对象
        explicit CoroManager(std::coroutine_handle<promise_type> handle) {
            this->handle = handle;
            std::cout << "explicit CoroRAII(std::coroutine_handle<> handle) {}" << std::endl;
        }
        // 3. 返回结果
        int value() {
            return handle.promise().value;
        }
        // 封装其他 handle 操作
        void resume() {
            if (!handle.done()) {
                handle.resume();
            }
        }
        // 析构函数初始化 handle 对象
        ~CoroManager() {
            if (handle) {
                handle.destroy();
            }
            std::cout << "~CoroRAII() {}" << std::endl;
        }
    };
    // 暂停: 保存函数状态(局部变量，参数信息，暂停位置)
    // 恢复: 恢复函数状态
    CoroManager my_coroutine(void) {
        int val = 100;
        std::cout << "协程执行" << std::endl;
        co_yield val++; // 挂起点
        std::cout << "协程执行" << std::endl;
        co_yield val++; // 挂起点
        std::cout << "协程执行" << std::endl;
        co_yield val++; // 挂起点
    }

    void test() {
        CoroManager coro = my_coroutine();

        coro.handle.resume();
        std::cout << "第一次返回的值:" << coro.handle.promise().value << std::endl;
        coro.handle.resume();
        std::cout << "第二次返回的值:" << coro.handle.promise().value << std::endl;
        coro.handle.resume();
        std::cout << "第三次返回的值:" << coro.handle.promise().value << std::endl;
    }
} // namespace ns2_co_yeild

namespace ns2_co_yeild_return {
    //     2.4 co_yield
    // 与 co_return 直接终止协程执行不同，co_yield
    // 并不会结束协程，而是先向调用方生成一个中间值，再将自身挂起。
    // 它无需依赖任何外部事件，完全由协程主动触发挂起，后续需等待调用方显式恢复才能继续执行。

    // 具体的执行流程，当协程执行到 co_yield value; 时：
    // 会调用 auto promise_type::yield_value(T value) 函数，其返回值决定协程在 co_yield 后是否立即挂起：

    // std::suspend_always：协程挂起，调用者可以从外部通过 resume() 恢复执行
    // std::suspend_never：协程不挂起，继续执行
    struct CoroManager {
        struct promise_type {
            int value;
            // 创建协程操作管理对象
            CoroManager get_return_object() {
                std::cout << "CoroRAII get_return_object() {}" << std::endl;
                return CoroManager{ std::coroutine_handle<promise_type>::from_promise(*this) };
            }

            // 决定协程创建后是否马上执行
            // std::suspend_never：不挂起
            // std::suspend_always：挂起
            std::suspend_always initial_suspend() {
                std::cout << "std::suspend_never initial_suspend() {}" << std::endl;
                return {};
            }
            // 2. 存储结果
            void return_value(int value) {
                std::cout << "协程逻辑执行结束" << std::endl;
                this->value = value;
            }

            std::suspend_always yield_value(int value) {
                std::cout << "std::suspend_always yield_value(int value){}" << std::endl;
                this->value = value;
                return {};
            }

            // 协程执行完后是否马上销毁
            // std::suspend_never：不挂起，立即销毁资源
            // std::suspend_always：挂起，不立即销毁，等待外部 destroy 释放资源
            std::suspend_always final_suspend() noexcept {
                std::cout << "std::suspend_always final_suspend() noexcept {}" << std::endl;
                return {};
            }

            // 协程中有未处理的异常时如何处理
            void unhandled_exception() {
                std::cerr << "未处理的异常" << std::endl;
                // std::terminate();
            }
        };
        // 如果模板空白参数，表示handle智能控制协程的创建,销毁和恢复
        std::coroutine_handle<promise_type> handle;
        // 构造函数初始化 handle 对象
        explicit CoroManager(std::coroutine_handle<promise_type> handle) {
            this->handle = handle;
            std::cout << "explicit CoroRAII(std::coroutine_handle<> handle) {}" << std::endl;
        }
        // 3. 返回结果
        int value() {
            return handle.promise().value;
        }
        // 封装其他 handle 操作
        void resume() {
            if (!handle.done()) {
                handle.resume();
            }
        }
        // 析构函数初始化 handle 对象
        ~CoroManager() {
            if (handle) {
                handle.destroy();
            }
            std::cout << "~CoroRAII() {}" << std::endl;
        }
    };
    // 暂停: 保存函数状态(局部变量，参数信息，暂停位置)
    // 恢复: 恢复函数状态
    CoroManager my_coroutine(void) {
        int val = 100;
        std::cout << "协程执行" << val << std::endl;
        co_yield val++; // 挂起点
        std::cout << "协程执行" << val << std::endl;
        co_yield val++; // 挂起点
        std::cout << "协程执行" << val << std::endl;
        co_yield val++; // 挂起点

        std::cout << "协程最终执行" << val << std::endl;
        co_return val;
    }

    void test() {
        CoroManager coro = my_coroutine();

        coro.handle.resume();
        std::cout << "第一次返回的值:" << coro.handle.promise().value << std::endl;
        coro.handle.resume();
        std::cout << "第二次返回的值:" << coro.value() << std::endl;
        coro.handle.resume();
        std::cout << "第三次返回的值:" << coro.handle.promise().value << std::endl;
        coro.resume();

        std::cout << "最终返回的值:" << coro.value() << std::endl;
    }
} // namespace ns2_co_yeild_return

namespace ns2_co_await {
    // 2.5 co_await
    // co_yield 挂起的逻辑很简单，就是返回结果后挂起。co_await
    // 需要根据条件进行挂起，挂起的时候，可能还需要执行某些操作。恢复的时候，也会执行某些逻辑。这也决定了 co_await
    // 后面不能是简单的表达式，而是一个可等待对象（实现 awaitable 协议的对象）。

    struct MyAwaiter {
        // 1. 是否直接执行
        bool await_ready() const noexcept {
            bool flag = false;
            std::cout << "是否执行：" << std::boolalpha << flag << std::endl;
            // true 不挂起：直接执行 await_resume 函数
            // false 挂起：直接执行 await_suspend 函数
            return flag;
        }
        // 2. 挂起时调用
        // 返回 void：执行后挂起 最常用
        // 返回 bool：true 表示执行完后挂起，false 表示执行完后不挂起，继续执行 await_resume 函数
        // 返回 handle：表示执行完后，继续恢复执行 handle 关联的协程
        bool await_suspend(std::coroutine_handle<> h) noexcept {
            std::cout << "协程挂起" << std::endl;
            // 如果返回true，表示挂起协程
            // 如果返回false，表示不挂起协程, 继续执行 await_resume 函数
            return true;

            // handle关联另一个协程，挂起当前协程。转而去恢复handler相关的协程
            // return h; // 返回 handle：表示执行完后，继续恢复执行 handle 关联的协程
        }
        // 3. 恢复时调用
        // 协程恢复后执行，返回 co_await 的结果
        int await_resume() noexcept {
            std::cout << "协程执行" << std::endl;
            return 100;
        }
    };
    struct CoroManager {
        struct promise_type {
            CoroManager get_return_object() {
                return CoroManager{ std::coroutine_handle<promise_type>::from_promise(*this) };
            }

            std::suspend_always initial_suspend() {
                return std::suspend_always{};
            }

            void return_void() {
                std::cout << "协程逻辑执行结束" << std::endl;
            }

            std::suspend_always final_suspend() noexcept {
                return std::suspend_always{};
            }

            void unhandled_exception() {}
        };
        std::coroutine_handle<promise_type> handle;
        explicit CoroManager(std::coroutine_handle<promise_type> handle) {
            this->handle = handle;
        }
        void resume() {
            if (!handle.done()) {
                handle.resume();
            }
        }
        ~CoroManager() {
            if (handle) {
                handle.destroy();
            }
            std::cout << "协程销毁~CoroRAII() {}" << std::endl;
        }
    };
    CoroManager coro_function(void) {
        int ret = co_await MyAwaiter{};
        std::cout << "协程结果: " << ret << std::endl;
        co_return;
    }

    void test() {
        CoroManager coro = coro_function();
        coro.resume();
        // coro.resume();
    }
} // namespace ns2_co_await

namespace ns2_co_await_transform {
    // 在 promise_type 中定义 await_transform，
    // 可以拦截 co_await 后的表达式，并将其转换为一个满足 awaitable 协议的对象，无论原始表达式本身是否可等待。

    struct MyAwaiter {
        int value;
        MyAwaiter() {
            this->value = -1;
        }
        MyAwaiter(int value) {
            this->value = value;
        }
        // 1. 是否直接执行
        bool await_ready() const noexcept {
            bool flag = false;
            std::cout << "是否执行：" << std::boolalpha << flag << std::endl;
            // true 不挂起：直接执行 await_resume 函数
            // false 挂起：直接执行 await_suspend 函数
            return flag;
        }
        // 2. 挂起时调用
        // 返回 void：执行后挂起 最常用
        // 返回 bool：true 表示执行完后挂起，false 表示执行完后不挂起，继续执行 await_resume 函数
        // 返回 handle：表示执行完后，继续恢复执行 handle 关联的协程
        void await_suspend(std::coroutine_handle<> h) noexcept {
            std::cout << "协程挂起" << std::endl;
            // 如果返回true，表示挂起协程
            // 如果返回false，表示不挂起协程, 继续执行 await_resume 函数
            // return false;

            // handle关联另一个协程，挂起当前协程。转而去恢复handler相关的协程
            // return h; // 返回 handle：表示执行完后，继续恢复执行 handle 关联的协程
        }
        // 3. 恢复时调用
        // 协程恢复后执行，返回 co_await 的结果
        int await_resume() noexcept {
            std::cout << "协程执行" << std::endl;
            return value;
        }
    };
    struct CoroManager {
        struct promise_type {
            CoroManager get_return_object() {
                return CoroManager{ std::coroutine_handle<promise_type>::from_promise(*this) };
            }

            std::suspend_always initial_suspend() {
                return std::suspend_always{};
            }

            void return_void() {
                std::cout << "协程逻辑执行结束" << std::endl;
            }

            std::suspend_always final_suspend() noexcept {
                return std::suspend_always{};
            }

            void unhandled_exception() {}

            MyAwaiter await_transform(int value) {
                return MyAwaiter{ value };
            }

            MyAwaiter await_transform(MyAwaiter a) {
                return a;
            }
        };
        std::coroutine_handle<promise_type> handle;
        explicit CoroManager(std::coroutine_handle<promise_type> handle) {
            this->handle = handle;
        }
        void resume() {
            if (!handle.done()) {
                handle.resume();
            }
        }
        ~CoroManager() {
            if (handle) {
                handle.destroy();
            }
            std::cout << "协程销毁~CoroRAII() {}" << std::endl;
        }
    };
    CoroManager coro_function(void) {
        // co_await后面要不就是可等待对象，要不就是通过 await_transform 转换为可等待对象
        int ret = co_await 100; // 相当于 co_await promise_type::await_transform(100);
        // int ret2 = co_await MyAwaiter{};
        std::cout << "协程结果: " << ret << std::endl;
        co_return;
    }

    void test() {
        CoroManager coro = coro_function();
        coro.resume();
        coro.resume();
    }
} // namespace ns2_co_await_transform

// 3. 协程帧
// 协程帧是编译器为协程生成的一块独立存储区域，用于保存协程跨 co_await/co_yield 边界时必须保留的全部状态。它承载的内容包括局部变量、promise
// 对象、当前执行位置以及挂起点信息，是协程实现挂起与恢复执行的核心数据结构。

// 在 C++20 协程中，当一个协程被创建时，编译器默认会通过 new 为其分配协程帧（coroutine frame）所需的内存；当协程执行完毕并销毁时，则通过 delete 释放该内存。

// 这种默认行为对于大多数普通应用场景是足够安全且高效的。然而，在某些高性能或高并发场景下（例如每秒需要创建成千上万个短生命周期协程的服务器程序），频繁调用
// new/delete 会带来显著的性能开销：不仅增加了内存分配/回收的 CPU 时间，还可能引发内存碎片，进而成为系统瓶颈。

// 为了解决这个问题，C++ 允许开发者通过自定义协程的内存分配策略（例如重载 operator new 和 operator
// delete）来接管协程帧的内存管理。这样可以大幅降低分配成本、提升内存访问局部性，并使性能表现更加可预测。

// 但需要注意的是，自定义内存管理会增加代码复杂度和维护成本。
// 因此，除非你的程序确实面临协程数量庞大、生命周期极短、且内存分配已成为性能瓶颈的情况，否则通常没有必要放弃默认的内存管理机制。
namespace ns2_coroutine_frame {
    struct CoroManager {
        struct promise_type {
            static void* operator new(size_t size) {
                void* ptr = ::operator new(size);
                std::cout << "分配协程帧内存 " << size << ", " << ptr << std::endl;
                return ptr;
            }
            static void operator delete(void* ptr) {
                std::cout << "释放协程帧内存 " << ptr << std::endl;
                ::operator delete(ptr);
            }

            int value;
            CoroManager get_return_object() {
                return CoroManager{ std::coroutine_handle<promise_type>::from_promise(*this) };
            }
            std::suspend_always initial_suspend() {
                return std::suspend_always{};
            }
            std::suspend_always final_suspend() noexcept {
                return std::suspend_always{};
            }
            void unhandled_exception() {}
            void return_value(int value) {
                std::cout << "协程结束 " << value << std::endl;
                this->value = value;
            }
            std::suspend_always yield_value(int value) {
                std::cout << "协程暂停 " << value << std::endl;
                this->value = value;
                return std::suspend_always{};
            }
        };

        std::coroutine_handle<promise_type> handle;
        explicit CoroManager(std::coroutine_handle<promise_type> handle) {
            this->handle = handle;
        }
        void resume() {
            handle.resume();
        }
        ~CoroManager() {
            handle.destroy();
        }
        int get_value() {
            return handle.promise().value;
        }
    };

    CoroManager my_coroutinue() {
        int value = 100;
        std::cout << "my_coroutinue 协程开始 " << value << std::endl;
        co_yield value++;
        std::cout << "my_coroutinue 协程执行 " << value << std::endl;
        co_yield value++;
        std::cout << "my_coroutinue 协程执行 " << value << std::endl;
        co_yield value++;

        std::cout << "my_coroutinue 协程结束 " << value << std::endl;
        co_return value;
    }
    void test() {
        CoroManager coro = my_coroutinue();
        coro.resume();
        std::cout << "获取结果 " << coro.get_value() << std::endl;
        coro.resume();
        std::cout << "获取结果 " << coro.get_value() << std::endl;
        coro.resume();
        std::cout << "获取结果 " << coro.get_value() << std::endl;
        coro.resume();
        std::cout << "获取结果 " << coro.get_value() << std::endl;
    }
} // namespace ns2_coroutine_frame

namespace ns_fibonacci_nomal {
    void test() {
        std::cout << "普通函数版本" << std::endl;
        demo();
    }
} // namespace ns_fibonacci_nomal
namespace ns_fibonacci_coroutinue {
    void test() {
        std::cout << "协程函数版本" << std::endl;
        demo_coroutinue();
    }
} // namespace ns_fibonacci_coroutinue
namespace ns_event_loop {
    void test() {
        test_event_loop();
    }
} // namespace ns_event_loop
int main() {
    // std::cout << "----------------" << "\n";
    // ns1::test();

    // std::cout << "----------------" << "\n";
    // ns2_co_return::test();
    // CoroRAII get_return_object() {}
    // explicit CoroRAII(std::coroutine_handle<> handle) {}
    // std::suspend_never initial_suspend() {}
    // 协程执行
    // 协程执行
    // 协程逻辑执行结束
    // std::suspend_always final_suspend() noexcept {}
    // ~CoroRAII() {}

    // std::cout << "----------------" << "\n";
    // ns2_co_return_value::test();
    // CoroRAII get_return_object() {}
    // explicit CoroRAII(std::coroutine_handle<> handle) {}
    // std::suspend_never initial_suspend() {}
    // 协程执行
    // 协程执行
    // 协程逻辑执行结束
    // std::suspend_always final_suspend() noexcept {}
    // 100
    // ~CoroRAII() {}

    // std::cout << "----------------" << "\n";
    // ns2_co_return_exception::test();
    // CoroRAII get_return_object() {}
    // explicit CoroRAII(std::coroutine_handle<> handle) {}
    // std::suspend_never initial_suspend() {}
    // 协程执行
    // 未处理的异常
    // std::suspend_always final_suspend() noexcept {}
    // 协程的返回值: 6881372
    // 协程的返回值: 6881372
    // ~CoroRAII() {}

    // std::cout << "----------------" << "\n";
    // ns2_co_yeild::test();
    // CoroRAII get_return_object() {}
    // explicit CoroRAII(std::coroutine_handle<> handle) {}
    // std::suspend_never initial_suspend() {}
    // 协程执行
    // std::suspend_always yield_value(int value){}
    // 第一次返回的值:100
    // 协程执行
    // std::suspend_always yield_value(int value){}
    // 第二次返回的值:101
    // 协程执行
    // std::suspend_always yield_value(int value){}
    // 第三次返回的值:102
    // ~CoroRAII() {}

    // std::cout << "----------------" << "\n";
    // ns2_co_yeild_return::test();
    // CoroRAII get_return_object() {}
    // explicit CoroRAII(std::coroutine_handle<> handle) {}
    // std::suspend_never initial_suspend() {}
    // 协程执行100
    // std::suspend_always yield_value(int value){}
    // 第一次返回的值:100
    // 协程执行101
    // std::suspend_always yield_value(int value){}
    // 第二次返回的值:101
    // 协程执行102
    // std::suspend_always yield_value(int value){}
    // 第三次返回的值:102
    // 协程最终执行103
    // 协程逻辑执行结束
    // std::suspend_always final_suspend() noexcept {}
    // 最终返回的值:103
    // ~CoroRAII() {}

    // std::cout << "----------------" << "\n";
    // ns2_co_await::test();
    // 是否执行：false
    // 协程挂起
    // 协程销毁~CoroRAII() {}

    // std::cout << "----------------" << "\n";
    // ns2_co_await_transform::test();

    // std::cout << "----------------" << "\n";
    // ns2_coroutine_frame::test();
    // 分配协程帧内存 40, 0x286a2f29c40
    // my_coroutinue 协程开始 100
    // 协程暂停 100
    // 获取结果 100
    // my_coroutinue 协程执行 101
    // 协程暂停 101
    // 获取结果 101
    // my_coroutinue 协程执行 102
    // 协程暂停 102
    // 获取结果 102
    // my_coroutinue 协程结束 103
    // 协程结束 103
    // 获取结果 103
    // 释放协程帧内存 0x286a2f29c40

    // std::cout << "----------------" << "\n";
    // ns_fibonacci_nomal::test();
    // // 0, 1, 1, 2, 3, 5, 8, 13, 21, 34,

    // std::cout << "----------------" << "\n";
    // ns_fibonacci_coroutinue::test();

    std::cout << "----------------" << "\n";
    ns_event_loop::test();
}