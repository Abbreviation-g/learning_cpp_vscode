#pragma once
#include <condition_variable>
#include <coroutine>
#include <cstddef>
#include <exception>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>
#include <chrono>

// 异步编程是一种以避免发起任务的执行线程被阻塞为目标的编程思想。
// 它通过将等待操作从当前执行路径中剥离，使线程在等待期间仍能继续处理其他任务，从而提升线程的整体利用效率。
// 在工程实现上，异步编程通常会结合多线程、线程池、多路I/O 复用、定时器等机制来承载和管理这些等待。

// 初始化：将协程任务注册到事件循环中
// 开启事件循环：事件循环调度任务1，当发生阻塞时候，任务1挂起。
// 执行权交给事件循环，事件循环调度任务2。任务1在挂起期间如果完成阻塞，通知事件循环，事件循环在合适时机再恢复任务1的执行。
// 实现步骤
// 1. 将任务1和任务2封装为协程函数
// 2. 将 sleep_for 函数变为异步版本 (即把 sleep_for 函数封装为可等待对象)
// 3. 封装一个任务调度器 (事件循环)
extern void test_event_loop();

// 3. 封装一个任务调度器 (事件循环)
class EventLoop {
private:
    // 任务队列 (就绪任务)
    std::queue<std::coroutine_handle<>> my_queue;
    std::mutex my_mutex;
    // 通知
    std::condition_variable my_cv;
    // 记录任务数量
    size_t number{ 0 };

public:
    // 初始化：将任务添加到任务队列中
    void add_task(std::coroutine_handle<> handle) {
        {
            std::lock_guard<std::mutex> lock{ my_mutex };
            my_queue.push(handle);
        }
        ++number;
    }
    // 通知：当挂起的任务结束等待，通知事件循环重新调度执行
    void post(std::coroutine_handle<> handle) {
        {
            std::lock_guard<std::mutex> lock{ my_mutex };
            my_queue.push(handle);
        }
        my_cv.notify_one();
    }
    // 事件循环的调度逻辑
    void run() {
        while (true) {
            std::coroutine_handle<> my_handle;
            {
                std::unique_lock<std::mutex> lock{ my_mutex };
                // 如果队列为非空，结束阻塞
                // 如果任务数为零，结束阻塞
                my_cv.wait(lock, [&]() {
                    return !my_queue.empty() || 0 == number;
                });
                if (my_queue.empty() && 0 == number) {
                    std::cout << "任务执行完毕" << std::endl;
                    break;
                }
                my_handle = my_queue.front();
                my_queue.pop();
            }
            if (!my_handle) {
                continue;
            }
            // 恢复执行任务
            my_handle.resume();
            if (my_handle.done()) {
                --number;
                my_handle.destroy();
            }
        }
    }
};

// 1. 将任务1和任务2封装为协程函数
struct Task {
    struct promise_type {
        Task get_return_object() {
            return Task{ std::coroutine_handle<promise_type>::from_promise(*this) };
        }
        std::suspend_always initial_suspend() {
            return {};
        }
        std::suspend_always final_suspend() noexcept {
            return {};
        }
        void return_void() {
        }
        void unhandled_exception() {
            std::terminate();
        }
    };

    std::coroutine_handle<promise_type> handle;
    explicit Task(std::coroutine_handle<promise_type> h) : handle(h) {}
    operator std::coroutine_handle<>() {
        return handle;
    }
};
inline EventLoop eventLoop;

// 2. 将 sleep_for 函数变为异步版本 (即把 sleep_for 函数封装为可等待对象)
struct AsyncSleepFor {
    // 等待几秒钟
    int seconds{ 0 };
    // 1. 是否直接执行
    // true 不挂起：直接执行 await_resume 函数
    // false 挂起：直接执行 await_suspend 函数
    bool await_ready() const noexcept {
        return false;
    }
    // 2. 挂起时调用
    // 返回 void：执行后挂起 最常用
    // 返回 bool：true 表示执行完后挂起，false 表示执行完后不挂起，继续执行 await_resume 函数
    // 返回 handle：表示执行完后，继续恢复执行 handle 关联的协程
    void await_suspend(std::coroutine_handle<> handle) noexcept {
        std::thread{ [handle, duration = seconds] {
            std::this_thread::sleep_for(std::chrono::seconds{ duration });
            // 等待结束后，通知事件循环(调度器)
            eventLoop.post(handle);
        } }.detach();
    }
    // 3. 恢复时调用
    // 协程恢复后执行，返回 co_await 的结果
    void await_resume() noexcept {}
};
