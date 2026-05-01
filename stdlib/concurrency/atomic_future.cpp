#include <atomic>
#include <chrono>
#include <future>
#include <iostream>
#include <thread>
#include <vector>

using namespace std::chrono_literals;

// --- atomic (lock-free operations on shared variables) ---
void atomic_demo() {
    std::cout << "=== atomic ===\n";

    std::atomic<int> counter{0};

    auto increment = [&](int n) {
        for (int i = 0; i < n; ++i)
            counter.fetch_add(1, std::memory_order_relaxed);
    };

    std::vector<std::thread> threads;
    for (int i = 0; i < 8; ++i) threads.emplace_back(increment, 10000);
    for (auto& t : threads) t.join();

    std::cout << "counter = " << counter.load() << " (expected 80000)\n";

    // CAS — compare-and-swap: atomic read-modify-write
    int expected = counter.load();
    bool swapped = counter.compare_exchange_strong(expected, 0);
    std::cout << "reset to 0: " << swapped << ", now: " << counter.load() << "\n";

    // Atomic flag — lowest-level, guaranteed lock-free
    std::atomic_flag flag = ATOMIC_FLAG_INIT;
    std::cout << "test_and_set: " << flag.test_and_set() << "\n";
    flag.clear();
    std::cout << "after clear, test: " << flag.test() << "\n";
}

// --- future / promise / async ---
void future_demo() {
    std::cout << "=== future/promise/async ===\n";

    // async — runs task (possibly in another thread), returns future
    auto f = std::async(std::launch::async, [] {
        std::this_thread::sleep_for(10ms);
        return 42;
    });

    std::cout << "doing other work...\n";
    std::cout << "async result = " << f.get() << "\n";  // blocks until ready

    // promise/future pair — manual fulfillment
    std::promise<std::string> prom;
    std::future<std::string> fut = prom.get_future();

    std::thread t{[&prom] {
        std::this_thread::sleep_for(5ms);
        prom.set_value("data from thread");
    }};

    std::cout << "waiting for promise...\n";
    std::cout << "got: " << fut.get() << "\n";
    t.join();

    // packaged_task — wraps a callable for deferred execution
    std::packaged_task<int(int, int)> task{[](int a, int b) { return a + b; }};
    auto result = task.get_future();
    std::thread t2{std::move(task), 10, 32};
    t2.join();
    std::cout << "packaged_task: " << result.get() << "\n";

    // shared_future — multiple threads can wait on the same result
    std::promise<int> sp;
    std::shared_future<int> sf = sp.get_future().share();

    auto waiter = [sf](int id) {
        std::cout << "waiter " << id << " got " << sf.get() << "\n";
    };

    std::thread w1{waiter, 1}, w2{waiter, 2};
    sp.set_value(99);
    w1.join(); w2.join();
}

int main() {
    atomic_demo();
    future_demo();
    return 0;
}
