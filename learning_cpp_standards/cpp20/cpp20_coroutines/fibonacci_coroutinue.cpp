#include <iostream>
#include "fibonacci_coroutinue.hpp"

inline void demo_coroutinue2() {
    auto generator = fibonacci_coroutinue();
    for (int i = 0; i < 10; i++) {
        generator.next();
        int val = generator.value();
        std::cout << val << ", ";
    }
    std::cout << std::endl;
}
