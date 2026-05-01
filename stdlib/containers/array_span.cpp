#include <algorithm>
#include <array>
#include <iostream>
#include <numeric>
#include <span>
#include <vector>

// span allows writing one function that works on arrays, vectors, raw arrays
void print_span(std::span<const int> data) {
    for (int x : data) std::cout << x << " ";
    std::cout << "\n";
}

void fill_iota(std::span<int> data, int start = 0) {
    std::iota(data.begin(), data.end(), start);
}

int main() {
    // --- std::array (fixed-size, stack-allocated, no decay to pointer) ---
    std::array<int, 5> arr{10, 20, 30, 40, 50};

    std::cout << "array: ";
    for (int x : arr) std::cout << x << " ";
    std::cout << "\n";

    // Works with all STL algorithms
    std::sort(arr.begin(), arr.end(), std::greater<int>{});
    std::cout << "reversed: ";
    for (int x : arr) std::cout << x << " ";
    std::cout << "\n";

    // Size known at compile time
    static_assert(arr.size() == 5);

    // 2D std::array
    std::array<std::array<int, 3>, 3> matrix{};
    for (std::size_t i = 0; i < 3; ++i) matrix[i][i] = 1;
    for (auto& row : matrix) {
        for (int x : row) std::cout << x << " ";
        std::cout << "\n";
    }

    // --- std::span (non-owning view over contiguous memory) ---
    std::array<int, 6> data{};
    fill_iota(data);
    print_span(data);

    std::vector<int> vec(8);
    fill_iota(vec, 10);
    print_span(vec);

    int raw[4]{100, 200, 300, 400};
    print_span(raw);

    // Sub-span (view into a slice)
    std::span<int> full{vec};
    auto first_half = full.subspan(0, full.size() / 2);
    auto second_half = full.subspan(full.size() / 2);

    std::cout << "first half:  "; print_span(first_half);
    std::cout << "second half: "; print_span(second_half);

    // Static extent — size encoded in type
    std::span<int, 4> fixed{raw};
    static_assert(fixed.size() == 4);
    std::cout << "fixed span: "; print_span(fixed);

    return 0;
}
