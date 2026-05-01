#include <coroutine>
#include <exception>
#include <iostream>
#include <optional>

// Minimal generator using C++20 coroutines primitives.
// The standard library does not ship std::generator until C++23 —
// so we build our own here to understand the machinery.
template <typename T>
struct Generator {
    struct promise_type {
        T value_;

        Generator get_return_object() {
            return Generator{Handle::from_promise(*this)};
        }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(T v) noexcept {
            value_ = v;
            return {};
        }
        void return_void() {}
        void unhandled_exception() { std::terminate(); }
    };

    using Handle = std::coroutine_handle<promise_type>;

    explicit Generator(Handle h) : handle_(h) {}
    ~Generator() { if (handle_) handle_.destroy(); }

    Generator(const Generator&) = delete;
    Generator(Generator&& other) noexcept : handle_(other.handle_) {
        other.handle_ = nullptr;
    }

    bool next() {
        handle_.resume();
        return !handle_.done();
    }

    T value() const { return handle_.promise().value_; }

private:
    Handle handle_;
};

Generator<int> range(int start, int end, int step = 1) {
    for (int i = start; i < end; i += step)
        co_yield i;
}

Generator<int> fibonacci() {
    int a = 0, b = 1;
    while (true) {
        co_yield a;
        auto next = a + b;
        a = b;
        b = next;
    }
}

int main() {
    std::cout << "range(0, 10, 2): ";
    for (auto gen = range(0, 10, 2); gen.next();)
        std::cout << gen.value() << " ";
    std::cout << "\n";

    std::cout << "fibonacci: ";
    auto fib = fibonacci();
    for (int i = 0; i < 10 && fib.next(); ++i)
        std::cout << fib.value() << " ";
    std::cout << "\n";

    return 0;
}
