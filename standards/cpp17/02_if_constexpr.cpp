#include <iostream>
#include <string>
#include <type_traits>

// if constexpr lets a single template handle different types
// without SFINAE or overload sets.
template <typename T>
std::string describe(T val) {
    if constexpr (std::is_integral_v<T>) {
        return "integral: " + std::to_string(val);
    } else if constexpr (std::is_floating_point_v<T>) {
        return "float: " + std::to_string(val);
    } else if constexpr (std::is_same_v<T, std::string>) {
        return "string: " + val;
    } else {
        return "unknown type";
    }
}

// Recursive variadic with if constexpr — cleaner than tag dispatch
template <typename T, typename... Rest>
void print_types(T&& first, Rest&&... rest) {
    std::cout << describe(std::forward<T>(first)) << "\n";
    if constexpr (sizeof...(rest) > 0)
        print_types(std::forward<Rest>(rest)...);
}

// if constexpr in a non-template context: inline conditions that affect
// which branch is compiled (both branches must be syntactically valid,
// but only the taken branch is instantiated)
template <bool Debug>
void do_work() {
    if constexpr (Debug)
        std::cout << "[debug] doing work\n";
    else
        std::cout << "doing work\n";
}

// C++17 inline variable (can be defined in headers)
inline constexpr int kMaxRetries = 3;

int main() {
    print_types(42, 3.14, std::string("hello"), 'x');

    do_work<true>();
    do_work<false>();

    std::cout << "kMaxRetries = " << kMaxRetries << "\n";

    return 0;
}
