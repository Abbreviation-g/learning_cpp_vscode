#include "event_loop.hpp"

Task task1() {
    std::cout << "task1 执行开始" << std::endl;
    // 同步版本 sleep_for 函数，在任何场景下都会阻塞当前线程
    // std::this_thread::sleep_for(std::chrono::seconds(5));

    co_await AsyncSleepFor{ 5 };
    std::cout << "task1 执行结束" << std::endl;
}
Task task2() {
    std::cout << "task2 执行开始" << std::endl;
    // std::this_thread::sleep_for(std::chrono::seconds(3));

    co_await AsyncSleepFor{ 3 };
    std::cout << "task2 执行结束" << std::endl;
}
Task task3() {
    std::cout << "task3 执行开始" << std::endl;
    // std::this_thread::sleep_for(std::chrono::seconds(3));

    co_await AsyncSleepFor{ 8 };
    std::cout << "task3 执行结束" << std::endl;
}
void test_event_loop() {
    auto start = std::chrono::steady_clock::now();

    // 创建任务
    auto t1 = task1();
    auto t2 = task2();
    auto t3 = task3();
    // 向事件循环中注册任务
    eventLoop.add_task(t1);
    eventLoop.add_task(t2);
    eventLoop.add_task(t3);
    // 开启事件循环(启动任务调度)
    eventLoop.run();

    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "程序耗时: " << duration.count() << "毫秒" << std::endl;
}