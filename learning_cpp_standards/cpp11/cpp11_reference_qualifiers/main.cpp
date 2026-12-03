#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>

// ‌引用限定符（Reference Qualifiers）‌ 是 C++11
// 引入的一项特性，允许开发者根据调用成员函数的对象是‌左值‌还是‌右值‌，来重载或限制成员函数的行为。

// 通过在成员函数声明的末尾添加 & 或
// &&，可以精确控制函数的调用场景，从而避免资源误用、防止悬空引用，并优化移动语义。
// 1. 基本语法与分类
// 引用限定符必须放在成员函数参数列表之后，const 修饰符之后（如果存在）。

// 表格
// 限定符	名称	含义	典型应用场景
// &	左值引用限定符	只能被‌左值‌对象调用	修改持久对象状态、返回内部引用
// &&	右值引用限定符	只能被‌右值‌对象调用
// 移动资源、临时对象优化、禁止临时对象调用危险函数 ‌组合形式：‌
// 引用限定符可以与 const 共存，形成四种常见的重载组合：

// void func() &：非 const 左值
// void func() const &：const 左值（也可被非 const 左值调用，若无更匹配的重载）
// void func() &&：非 const 右值
// void func() const &&：const 右值（较少见，通常用于禁止对 const 临时对象的操作或特定元编程场景）
// ‌注意‌：const 修饰的是对象的内容（即 this
// 指针指向的数据不可变），而引用限定符修饰的是对象本身的生命周期类别（即 this
// 指针所绑定的表达式是左值还是右值）。两者正交，互不影响。

// 2. 核心用途与解决的问题
// A. 防止悬空引用（Dangling References）
// 这是引用限定符最经典的应用场景。当成员函数返回内部成员的引用时，如果调用者是临时对象（右值），临时对象在表达式结束后立即销毁，导致返回的引用失效。
namespace ns1 {
    // ‌问题示例：‌
    namespace before {
        class TextBox {
        private:
            std::string text_;

        public:
            explicit TextBox(std::string text) : text_(std::move(text)) {}
            // 危险：无论左值右值都能调用
            const std::string &data() const {
                return text_;
            }
        };
        void test() {
            // 使用时：
            const std::string &str = TextBox{ "before" }.data();
            // TextBox 临时对象在分号处销毁，str 成为悬空引用，未定义行为！
            std::this_thread::sleep_for(std::chrono::milliseconds{ 1000 });
            std::cout << "const std::string &data() const" << "\t" << str << "\n";
        }
    } // namespace before
    // 解决方案：‌
    // 通过重载，区分左值和右值调用者。对于右值，返回值的拷贝而非引用，或者删除右值版本。
    namespace after {
        class TextBox {
        private:
            std::string text_;

        public:
            explicit TextBox(std::string text) : text_(std::move(text)) {}
            // 左值调用：安全，对象存活，返回引用
            const std::string &data() const & {
                return text_;
            }
            // 右值调用：对象即将销毁，返回拷贝，避免悬空
            std::string data() && {
                // std::move(text_) 让 text_
                // 以右值形式参与返回值的构造，通常会把字符串内容移动到一个独立的 std::string
                // 返回对象中。即使原对象随后销毁，返回对象仍然拥有自己的内容，因此不会留下悬空引用。
                // && 限定符表示这个方法只能由非 const
                // 右值对象调用。它不是避免悬空的关键；关键是返回值类型不是引用。移动后原对象仍有效，但其字符串状态不应假设为特定内容。
                return std::move(text_); // 触发移动构造，返回创建的独立的字符串
            }
            // const 右值调用
            std::string data() const && {
                // 因为它返回的是 std::string 对象本身，不是 std::string& 引用。函数会把 text_
                // 的内容拷贝到一个独立的返回对象中；调用对象销毁后，这个返回对象仍然有效，所以不会悬空。
                // 这里的 const && 只限制它由 const
                // 右值对象调用，并不负责避免悬空；避免悬空的关键是按值返回。由于 text_ 是
                // const，不能用普通的移动构造从它移动，因此这里会拷贝。
                return text_; // const 字符串会被拷贝到返回值中
            }
        };

        void test() {
            // 使用时：
            // 1 std::string data() &&
            std::string str1 = TextBox{ "before" }.data(); // 调用 std::string data() &&
            std::this_thread::sleep_for(std::chrono::milliseconds{ 1000 });
            std::cout << "std::string data() && \t" << str1 << "\n";

            // 2 std::string data() const &&
            const TextBox textbox{ "before" };
            std::string str2 = std::move(textbox).data(); // 调用 std::string data() const &&
            std::this_thread::sleep_for(std::chrono::milliseconds{ 1000 });
            std::cout << "std::string data() const && \t" << str2 << "\n";
        }
    } // namespace after
} // namespace ns1

// B. 实现高效的移动语义
// 当对象是右值（临时对象）时，我们可以“窃取”其内部资源，而不是进行昂贵的深拷贝。
// 引用限定符允许我们为右值对象提供专门的优化路径。
namespace ns2 {
    // 独占管理一段 int 数组；复制时深拷贝，移动时转移所有权。
    class Buffer {
    private:
        std::unique_ptr<int[]> data_;
        std::size_t size_;

    public:
        Buffer() noexcept : data_(), size_(0) {}

        // 从 source 复制 size 个元素；size 为 0 时允许 source 为空指针。
        Buffer(const int *source, std::size_t size) : data_(), size_(size) {
            if (size == 0) {
                return;
            }
            if (source == nullptr) {
                throw std::invalid_argument("source must not be null when size is non-zero");
            }

            data_.reset(new int[size]);
            std::copy_n(source, size, data_.get());
        }

        // 深拷贝，保证新对象拥有独立的数组。
        Buffer(const Buffer &other)
            : data_(other.size_ == 0 ? nullptr : new int[other.size_]), size_(other.size_) {
            if (size_ != 0) {
                std::copy_n(other.data_.get(), size_, data_.get());
            }
        }

        // 先准备好副本再替换当前数组，分配失败时当前对象保持不变。
        Buffer &operator=(const Buffer &other) {
            if (this != &other) {
                std::unique_ptr<int[]> copied_data(
                    other.size_ == 0 ? nullptr : new int[other.size_]);
                if (other.size_ != 0) {
                    std::copy_n(other.data_.get(), other.size_, copied_data.get());
                }
                data_ = std::move(copied_data);
                size_ = other.size_;
            }
            return *this;
        }

        // 转移数组所有权，并将源对象重置为空状态。
        Buffer(Buffer &&other) noexcept : data_(std::move(other.data_)), size_(other.size_) {
            other.size_ = 0;
        }

        // 释放当前数组并接管源对象的数组；支持自移动赋值。
        Buffer &operator=(Buffer &&other) noexcept {
            if (this != &other) {
                data_ = std::move(other.data_);
                size_ = other.size_;
                other.size_ = 0;
            }
            return *this;
        }

        std::size_t size() const noexcept {
            return size_;
        }
        const int *data() const noexcept {
            return data_.get();
        }
        // at 会检查边界，越界时抛出 std::out_of_range。
        int &at(std::size_t index) {
            if (index >= size_) {
                throw std::out_of_range("Buffer index out of range");
            }
            return data_[index];
        }
        const int &at(std::size_t index) const {
            if (index >= size_) {
                throw std::out_of_range("Buffer index out of range");
            }
            return data_[index];
        }
        // operator[] 不检查边界，调用者需保证 index 小于 size()。
        int &operator[](std::size_t index) noexcept {
            return data_[index];
        }
        const int &operator[](std::size_t index) const noexcept {
            return data_[index];
        }

        // 左值调用：正常拷贝
        Buffer clone() const & {
            return Buffer(*this); // 深拷贝
        }

        // 右值调用：移动资源
        Buffer clone() && {
            return std::move(*this); // 移动构造，零拷贝开销
        }
    };

    void test() {
        int arr[]{ 1, 2, 3, 4, 5 };
        Buffer buffer{ arr, sizeof(arr) / sizeof(int) };

        // 左值调用：正常拷贝// 调用 const & 版本，深拷贝
        Buffer b2 = buffer.clone();
        // 右值调用：移动资源// 调用 && 版本，移动资源
        Buffer b3 = Buffer{ b2 }.clone();
    }
} // namespace ns2

// C. 禁止对临时对象执行副作用操作
// 某些操作（如释放资源、写入日志、修改状态）如果作用在临时对象上，往往没有意义甚至有害。使用 &
// 限定符可以强制要求调用者必须是具名对象（左值）。
namespace ns3 {
    class ResourceHolder {
    private:
        std::unique_ptr<int> data_;

    public:
        explicit ResourceHolder(int value) : data_(new int(value)) {}

        ResourceHolder(const ResourceHolder &) = delete;
        ResourceHolder &operator=(const ResourceHolder &) = delete;
        ResourceHolder(ResourceHolder &&) noexcept = default;
        ResourceHolder &operator=(ResourceHolder &&) noexcept = default;

        int value() const {
            if (!data_) {
                throw std::logic_error("ResourceHolder has no resource");
            }
            return *data_;
        }

        bool has_resource() const noexcept {
            return static_cast<bool>(data_);
        }

        // 释放并销毁资源；只允许对具名对象调用。
        void release() & noexcept {
            data_.reset();
        }

        // 禁止对即将销毁的临时对象执行释放操作。
        void release() && = delete; // 显式禁止右值调用
    };

    void test() {
        ResourceHolder holder(42);
        std::cout << "resource value: " << holder.value() << '\n';

        ResourceHolder moved(std::move(holder));
        std::cout << "source owns resource after move: " << std::boolalpha << holder.has_resource()
                  << '\n';

        moved.release();
        std::cout << "resource exists after release: " << moved.has_resource() << '\n';
        // ResourceHolder(42).release(); // 编译错误：右值调用被禁止
    }
} // namespace ns3

// 3. 重载决议规则
//  编译器在选择成员函数时，会将调用对象的值类别作为重载决议的一部分：
//  ‌1.左值对象‌（如 obj、*ptr）：
//   优先匹配 func() & 或 func() const &。
//   如果没有带限定符的版本，也可以匹配不带限定符的函数（如果不带限定符，则左值右值皆可调用）。
//  ‌2.右值对象‌（如 MyClass()、std::move(obj)）：
//   优先匹配 func() && 或 func() const &&。
//   如果没有匹配的右值限定版本，且存在不带限定符的版本，则调用不带限定符的版本。
//  ‌ 注意‌：右值对象‌不能‌调用带有 & 限定符的函数。
namespace ns4 {
    struct Foo {
        void bar() & {
            std::cout << "Lvalue\n";
        }
        void bar() && {
            std::cout << "Rvalue\n";
        }
    };
    void test() {
        Foo f;
        f.bar(); // 输出: Lvalue (f 是左值)
        Foo().bar(); // 输出: Rvalue (Foo() 是右值)
        std::move(f).bar(); // 输出: Rvalue (std::move(f) 是右值)
    }
} // namespace ns4

// 4. 常见陷阱与注意事项
// 4.1 派生类重写（Override）‌：
// 引用限定符是函数签名的一部分。如果基类虚函数有引用限定符，派生类重写时‌必须‌保持完全一致（包括
// const
// 和引用限定符）。否则，派生类函数不会覆盖基类版本，而是形成一个新的重载，导致多态行为失效（静默错误）
namespace ns5 {
    struct Base {
        virtual void foo() && = 0;
        virtual void foo() & = 0;
    };
    struct Derived : Base {
        void foo() && override {} // 正确
        void foo() & override {} // 正确
        // void foo() {} // 错误：未覆盖基类版本
    };
    void test() {
        Derived d{};
    }
    // ‌4.2默认行为‌：
    // 如果不加任何引用限定符，成员函数既可以被左值调用，也可以被右值调用。这在 C++11
    // 之前是唯一的选择，但在现代 C++
    // 中，为了安全和效率，建议对涉及资源管理或返回引用的函数显式添加限定符。

    // 4.3 ‌std::move 的本质‌：
    // std::move(obj) 并不会立即移动数据，它只是将 obj
    // 转换为右值引用类型。真正的移动发生在后续调用的‌右值限定成员函数‌或‌移动构造函数/赋值运算符‌中。

    //     总结
    //     引用限定符是现代 C++ 接口设计的重要工具：

    // ‌安全性‌：防止临时对象导致的悬空引用。
    // ‌性能‌：为右值对象提供移动优化的路径。
    // ‌语义清晰‌：明确区分“修改持久状态”和“消耗临时资源”的操作。
    // 在设计类接口时，如果成员函数返回内部引用或涉及资源转移，应优先考虑使用引用限定符来约束调用者的值类别。
} // namespace ns5
int main() {
    ns1::before::test();
    std::cout << "----------------\n";
    ns1::after::test();
    std::cout << "----------------\n";
    ns2::test();
    std::cout << "----------------\n";
    ns3::test();
}