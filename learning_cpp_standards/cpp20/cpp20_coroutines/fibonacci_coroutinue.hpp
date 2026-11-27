#pragma once
#include <coroutine>
#include <iostream>

struct Generator {
    struct promise_type {
    private:
        int value;

    public:
        Generator get_return_object() {
            return Generator{ std::coroutine_handle<promise_type>::from_promise(*this) };
        }
        std::suspend_always initial_suspend() {
            return {};
        }
        std::suspend_always final_suspend() noexcept {
            return {};
        }
        std::suspend_always yield_value(int value) {
            this->value = value;
            return {};
        }
        void return_value(int value) {
            std::cout << "协程结束" << std::endl;
            this->value = value;
        }
        void unhandled_exception() {
        }

        int get_value() const {
            return value;
        }
    };

private:
    std::coroutine_handle<promise_type> handle;

public:
    explicit Generator(std::coroutine_handle<promise_type> h) : handle(h) {
    }
    void next() {
        handle.resume();
    }
    int value() const {
        return handle.promise().get_value();
    }
    ~Generator() {
        handle.destroy();
    }
};

inline Generator fibonacci_coroutinue() {
    int prev1 = 0;
    int prev2 = 1;
    while (true) {
        int current = prev1;
        int next = prev1 + prev2;

        prev1 = prev2;
        prev2 = next;

        co_yield current;
    }
}

inline void demo_coroutinue() {
    auto generator = fibonacci_coroutinue();
    for (int i = 0; i < 10; i++) {
        generator.next();
        int val = generator.value();
        std::cout << val << ", ";
    }
    std::cout << std::endl;
}
