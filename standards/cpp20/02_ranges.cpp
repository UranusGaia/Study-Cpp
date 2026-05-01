#include <algorithm>
#include <iostream>
#include <ranges>
#include <string>
#include <vector>

int main() {
    std::vector<int> v{5, 3, 8, 1, 9, 2, 7, 4, 6};

    // Ranges algorithms operate directly on containers — no begin/end needed
    std::ranges::sort(v);
    std::cout << "sorted: ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";

    // Views are lazy — no allocation, no copies
    // Compose with | operator
    auto even_squares = v
        | std::views::filter([](int x) { return x % 2 == 0; })
        | std::views::transform([](int x) { return x * x; });

    std::cout << "even squares: ";
    for (int x : even_squares) std::cout << x << " ";
    std::cout << "\n";

    // views::take / drop
    auto first3 = v | std::views::take(3);
    std::cout << "first 3: ";
    for (int x : first3) std::cout << x << " ";
    std::cout << "\n";

    // views::iota — generates a range [start, end)
    std::cout << "iota 1..5: ";
    for (int x : std::views::iota(1, 6)) std::cout << x << " ";
    std::cout << "\n";

    // views::reverse
    std::cout << "reversed: ";
    for (int x : v | std::views::reverse) std::cout << x << " ";
    std::cout << "\n";

    // Materialize a view into a vector (C++23 has ranges::to; C++20 uses this)
    std::vector<int> result;
    std::ranges::copy(even_squares, std::back_inserter(result));
    std::cout << "materialized: ";
    for (int x : result) std::cout << x << " ";
    std::cout << "\n";

    // views::split on strings (C++20 — part is a subrange, not a string_view)
    std::string csv = "one,two,three,four";
    for (auto part : csv | std::views::split(',')) {
        std::cout << std::string(part.begin(), part.end()) << " ";
    }
    std::cout << "\n";

    // ranges::find_if
    auto it = std::ranges::find_if(v, [](int x) { return x > 6; });
    if (it != v.end()) std::cout << "first > 6: " << *it << "\n";

    return 0;
}
