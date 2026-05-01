#include <chrono>
#include <functional>
#include <iostream>
#include <thread>
#include <vector>

using namespace std::chrono_literals;

void worker(int id, int iterations) {
    for (int i = 0; i < iterations; ++i) {
        std::cout << "thread " << id << " step " << i << "\n";
        std::this_thread::sleep_for(10ms);
    }
}

int main() {
    // Basic thread creation
    std::thread t1{worker, 1, 3};
    std::thread t2{worker, 2, 3};

    // join() blocks until the thread finishes
    t1.join();
    t2.join();

    // Thread with lambda
    int result = 0;
    std::thread t3{[&result] {
        result = 42;  // writing shared data is safe here because t3 has exclusive access
    }};
    t3.join();
    std::cout << "result = " << result << "\n";

    // detach() — thread runs independently; be careful about lifetime
    std::thread t4{[] {
        std::this_thread::sleep_for(5ms);
    }};
    t4.detach();  // we don't join — but this is fine since the work is trivial

    // Hardware concurrency hint
    std::cout << "hw_concurrency = " << std::thread::hardware_concurrency() << "\n";

    // Thread pool pattern (manual)
    const int N = std::thread::hardware_concurrency();
    std::vector<std::thread> pool;
    pool.reserve(N);

    std::vector<int> data(N * 10);
    int chunk = static_cast<int>(data.size()) / N;

    for (int i = 0; i < N; ++i) {
        pool.emplace_back([&data, i, chunk] {
            int start = i * chunk;
            int end = start + chunk;
            for (int j = start; j < end; ++j) data[j] = j * j;
        });
    }
    for (auto& t : pool) t.join();

    int sum = 0;
    for (int x : data) sum += x;
    std::cout << "thread pool sum of squares: " << sum << "\n";

    // this_thread utilities
    std::cout << "thread id: " << std::this_thread::get_id() << "\n";
    std::this_thread::yield();  // hint to scheduler to run other threads

    return 0;
}
