// C++23中头文件stacktrace的使用
// https://blog.csdn.net/fengbingchun/article/details/171593616
//    C++23新增了标准头文件<stacktrace>，用于在程序运行时获取调用栈(Stack
//    Trace/Backtrace)信息。它可以记录当前函数是由哪些函数逐层调用而来的，以及调用位置相关信息，例如函数名、源文件名、行号等。stacktrace提供一个标准化接口，让程序能够以相对统一的方式获取、保存、遍历、格式化调用栈，它适用于异常排查、日志系统、崩溃分析、调试工具、运行错误定位以及长期运行程序的故障诊断。

// 相关函数：

// 1.std::stacktrace_entry：表示单个栈帧。

// 2.std::stacktrace_entry::description：获取栈帧描述信息，通常为函数名称。

// 3.std::stacktrace_entry::source_file：获取源文件名。

// 4.std::stacktrace_entry::source_line：获取源代码 行号。

// 5.std::stacktrace：类型别名，保存调用栈中的多个栈帧。每个栈帧，能够通过std::stacktrace_entry查询相关信息。

// 6.std::stacktrace::current：静态函数，获取当前线程的调用栈。

// 7.std::to_string：将调用栈转换为字符串 。

#include <iostream>
#include <print>
#include <stacktrace>

void test_stacktrace() {
    auto trace = std::stacktrace::current();

    std::println("stack size:{}", trace.size());
    if (trace.empty()) {
        return;
    }
    if (!trace[0].operator bool()) {
        return;
    }
    std::println("stack0 description: {}", trace[0].description());
    std::println("stack0 source file: {}", trace[0].source_file());
    std::println("stack0 source line: {}", trace[0].source_line());
    std::println("stack0 string: {}", std::to_string(trace[0]));
    std::println("all trace: {}", trace);

    // clang-format off
    
    // stack size:5
    // stack0 description: test_stacktrace()
    // stack0 source file: C:/source/learning_cpp_vscode/learning_cpp_standards/cpp23/cpp23_stacktrace/main.cpp
    // stack0 source line: 27
    // stack0 string:  test_stacktrace() at C:/source/learning_cpp_vscode/learning_cpp_standards/cpp23/cpp23_stacktrace/main.cpp:27 [0x7ff62bd914fd]
    // all trace:    0#  test_stacktrace() at C:/source/learning_cpp_vscode/learning_cpp_standards/cpp23/cpp23_stacktrace/main.cpp:27 [0x7ff62bd914fd]
    //    1#  main at C:/source/learning_cpp_vscode/learning_cpp_standards/cpp23/cpp23_stacktrace/main.cpp:43 [0x7ff62bd917bc]
    //    2#  __tmainCRTStartup at D:/W/B/src/mingw-w64/mingw-w64-crt/crt/crtexe.c:266 [0x7ff62bd91156]
    //    3#  register_frame_ctor [0x7ff8a5817033]
    //    4#  register_frame_ctor [0x7ff8a7342650]

    // clang-format on
}

int main() {
    test_stacktrace();
}