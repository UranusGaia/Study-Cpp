#include <iostream>
#include <string>
#include <type_traits>

// Unary right fold: (pack op ...)
template <typename... Ts>
auto sum(Ts... args) { return (args + ...); }

// Unary left fold: (... op pack)
template <typename... Ts>
auto product(Ts... args) { return (... * args); }

// Binary fold with initial value: (init op ... op pack)
template <typename... Ts>
auto sum_with_base(int base, Ts... args) { return (base + ... + args); }

// Fold over comma — call f for each element
template <typename F, typename... Ts>
void for_each_arg(F&& f, Ts&&... args) {
    (f(std::forward<Ts>(args)), ...);
}

// All-of / any-of via fold
template <typename... Ts>
bool all_true(Ts... args) { return (... && args); }

template <typename... Ts>
bool any_true(Ts... args) { return (... || args); }

int main() {
    std::cout << "sum(1,2,3,4,5) = " << sum(1, 2, 3, 4, 5) << "\n";
    std::cout << "product(1,2,3,4,5) = " << product(1, 2, 3, 4, 5) << "\n";
    std::cout << "sum_with_base(100, 1,2,3) = " << sum_with_base(100, 1, 2, 3) << "\n";

    std::cout << "for_each: ";
    for_each_arg([](auto x) { std::cout << x << " "; }, 10, 3.14, "hi", 'z');
    std::cout << "\n";

    std::cout << "all_true(1,1,1) = " << all_true(true, true, true) << "\n";
    std::cout << "all_true(1,0,1) = " << all_true(true, false, true) << "\n";
    std::cout << "any_true(0,0,1) = " << any_true(false, false, true) << "\n";

    return 0;
}
