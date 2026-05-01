#include <algorithm>
#include <iostream>
#include <numeric>
#include <ranges>
#include <string>
#include <vector>

// Custom range: a fibonacci view
struct FibView : std::ranges::view_base {
    struct Iterator {
        using value_type = long long;
        using difference_type = std::ptrdiff_t;
        using iterator_category = std::input_iterator_tag;

        long long a = 0, b = 1;
        int remaining;

        Iterator() : remaining(0) {}
        explicit Iterator(int n) : remaining(n) {}

        long long operator*() const { return a; }
        Iterator& operator++() {
            auto next = a + b; a = b; b = next;
            --remaining;
            return *this;
        }
        Iterator operator++(int) { auto tmp = *this; ++*this; return tmp; }
        bool operator==(const Iterator& o) const { return remaining == o.remaining; }
    };

    int count_;
    explicit FibView(int n) : count_(n) {}
    Iterator begin() const { return Iterator{count_}; }
    Iterator end() const { return Iterator{0}; }
};

int main() {
    // --- Views and lazy evaluation ---
    auto v = std::views::iota(1, 20)
           | std::views::filter([](int x) { return x % 3 == 0; })
           | std::views::transform([](int x) { return x * x; })
           | std::views::take(5);

    std::cout << "multiples of 3 squared (first 5): ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";

    // Views are lazy — nothing runs until you iterate
    auto expensive = std::views::iota(0)  // infinite range!
                   | std::views::filter([](int x) { return x * x > 1000; })
                   | std::views::take(3);

    std::cout << "first 3 where x²>1000: ";
    for (int x : expensive) std::cout << x << " ";
    std::cout << "\n";

    // --- Composing views ---
    std::vector<std::string> words{"hello", "world", "foo", "bar", "baz", "qux"};
    auto long_words = words
        | std::views::filter([](const auto& s) { return s.size() > 3; })
        | std::views::transform([](const auto& s) {
              std::string up = s;
              std::ranges::transform(up, up.begin(), ::toupper);
              return up;
          });

    std::cout << "long words upper: ";
    for (const auto& w : long_words) std::cout << w << " ";
    std::cout << "\n";

    // --- Ranges algorithms ---
    std::vector<int> nums{5, 3, 8, 1, 9, 2};
    std::ranges::sort(nums);  // no begin/end needed
    std::cout << "sorted: "; for (int x : nums) std::cout << x << " "; std::cout << "\n";

    // Projection — sort by transformed key without modifying data
    std::vector<std::string> names{"Charlie", "Alice", "Bob"};
    std::ranges::sort(names, {}, [](const std::string& s) { return s.size(); });
    for (const auto& n : names) { std::cout << n << " "; }
    std::cout << "\n";

    // --- Custom view ---
    std::cout << "fib(10): ";
    for (long long x : FibView{10}) std::cout << x << " ";
    std::cout << "\n";

    // --- Index + value using enumerate (C++23 views::enumerate) ---
    // In C++20 use iota + zip workaround manually:
    std::cout << "indexed: ";
    int idx = 0;
    for (const auto& val : nums) std::cout << idx++ << ":" << val << " ";
    std::cout << "\n";

    return 0;
}
