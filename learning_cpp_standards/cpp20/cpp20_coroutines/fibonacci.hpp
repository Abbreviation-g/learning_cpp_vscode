#pragma once

#include <iostream>

inline int finonacci() {
    static int prev1 = 0;
    static int prev2 = 1;

    int current = prev1;
    int next = prev1 + prev2;

    prev1 = prev2;
    prev2 = next;

    return current;
}

inline void demo() {
    for (int i = 0; i < 10; i++) {
        int val = finonacci();
        std::cout << val << ", ";
    }
    std::cout << std::endl;
}
