#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <shared_mutex>
#include <string>
#include <thread>
#include <vector>

using namespace std::chrono_literals;

// --- mutex + lock_guard / unique_lock ---
void mutex_basics() {
    std::cout << "=== mutex ===\n";
    std::mutex mtx;
    int shared = 0;

    auto increment = [&](int n) {
        for (int i = 0; i < n; ++i) {
            std::lock_guard lock{mtx};  // RAII: locks on construction, unlocks on destruction
            ++shared;
        }
    };

    std::thread t1{increment, 10000};
    std::thread t2{increment, 10000};
    t1.join(); t2.join();
    std::cout << "shared = " << shared << " (expected 20000)\n";

    // unique_lock — more flexible (can unlock, try_lock, used with cv)
    std::unique_lock lock{mtx};  // locked
    ++shared;
    lock.unlock();               // manual unlock before scope ends
}

// --- condition_variable (producer/consumer) ---
void condition_variable_demo() {
    std::cout << "=== condition_variable ===\n";
    std::queue<int> q;
    std::mutex mtx;
    std::condition_variable cv;
    bool done = false;

    std::thread producer{[&] {
        for (int i = 0; i < 5; ++i) {
            {
                std::lock_guard lock{mtx};
                q.push(i);
            }
            cv.notify_one();
            std::this_thread::sleep_for(5ms);
        }
        {
            std::lock_guard lock{mtx};
            done = true;
        }
        cv.notify_all();
    }};

    std::thread consumer{[&] {
        while (true) {
            std::unique_lock lock{mtx};
            // Spurious wakeup protection: re-check predicate in lambda
            cv.wait(lock, [&]{ return !q.empty() || done; });
            while (!q.empty()) {
                std::cout << "  consumed " << q.front() << "\n";
                q.pop();
            }
            if (done) break;
        }
    }};

    producer.join();
    consumer.join();
}

// --- shared_mutex (reader/writer lock) ---
void shared_mutex_demo() {
    std::cout << "=== shared_mutex ===\n";
    std::shared_mutex rw;
    int value = 0;

    auto reader = [&](int id) {
        std::shared_lock lock{rw};  // multiple readers can hold this simultaneously
        std::cout << "reader " << id << " sees " << value << "\n";
    };

    auto writer = [&](int v) {
        std::unique_lock lock{rw};  // exclusive write lock
        value = v;
        std::cout << "writer set " << value << "\n";
    };

    std::vector<std::thread> threads;
    threads.emplace_back(reader, 1);
    threads.emplace_back(reader, 2);
    threads.emplace_back(writer, 42);
    threads.emplace_back(reader, 3);
    for (auto& t : threads) t.join();
}

int main() {
    mutex_basics();
    condition_variable_demo();
    shared_mutex_demo();
    return 0;
}
