#include <algorithm>
#include <iostream>
#include <map>
#include <ranges>
#include <set>
#include <string>
#include <vector>

int main() {
    // C++23: std::ranges::to — materialize any range into a container
    // Requires GCC 14+ or Clang 18+. With GCC 13 use std::ranges::copy + back_inserter.
#ifdef __cpp_lib_ranges_to_container
    auto evens = std::views::iota(1, 11)
        | std::views::filter([](int x) { return x % 2 == 0; })
        | std::ranges::to<std::vector<int>>();
    std::cout << "evens (ranges::to): ";
    for (int x : evens) std::cout << x << " ";
    std::cout << "\n";
#else
    // Fallback for compilers without ranges::to
    auto evens_view = std::views::iota(1, 11)
        | std::views::filter([](int x) { return x % 2 == 0; });
    std::vector<int> evens;
    std::ranges::copy(evens_view, std::back_inserter(evens));
    std::cout << "evens (copy): ";
    for (int x : evens) std::cout << x << " ";
    std::cout << "\n";
#endif

    // C++23: std::views::zip
    std::vector<std::string> keys{"a", "b", "c"};
    std::vector<int> vals{1, 2, 3};
    for (auto [k, v] : std::views::zip(keys, vals))
        std::cout << k << "=" << v << " ";
    std::cout << "\n";

    // C++23: std::views::enumerate
    std::vector<std::string> fruits{"apple", "banana", "cherry"};
    for (auto [i, fruit] : std::views::enumerate(fruits))
        std::cout << i << ": " << fruit << "\n";

    // C++23: std::views::chunk
    std::cout << "chunks of 3: ";
    for (auto chunk : std::views::iota(1, 10) | std::views::chunk(3)) {
        std::cout << "[";
        for (int x : chunk) std::cout << x << " ";
        std::cout << "] ";
    }
    std::cout << "\n";

    return 0;
}
