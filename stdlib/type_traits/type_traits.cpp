#include <iostream>
#include <type_traits>
#include <string>

// --- Type queries ---
template <typename T>
void describe_type() {
    std::cout << "  integral:    " << std::is_integral_v<T> << "\n";
    std::cout << "  float:       " << std::is_floating_point_v<T> << "\n";
    std::cout << "  pointer:     " << std::is_pointer_v<T> << "\n";
    std::cout << "  reference:   " << std::is_reference_v<T> << "\n";
    std::cout << "  const:       " << std::is_const_v<T> << "\n";
    std::cout << "  trivial:     " << std::is_trivially_copyable_v<T> << "\n";
    std::cout << "  destructible:" << std::is_destructible_v<T> << "\n";
}

// --- Type transformations ---
template <typename T>
void show_transforms() {
    using Base   = std::remove_reference_t<T>;
    using Bare   = std::remove_cv_t<Base>;
    using Const  = std::add_const_t<Bare>;
    using Ptr    = std::add_pointer_t<Bare>;

    std::cout << "remove_ref:   " << std::is_same_v<Base, int> << "\n";
    std::cout << "remove_cv:    " << std::is_same_v<Bare, int> << "\n";
    std::cout << "add_const:    " << std::is_const_v<Const> << "\n";
    std::cout << "add_pointer:  " << std::is_pointer_v<Ptr> << "\n";
}

// --- SFINAE with enable_if (pre-concepts approach) ---
template <typename T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
void only_ints(T x) { std::cout << "int: " << x << "\n"; }

template <typename T, std::enable_if_t<std::is_floating_point_v<T>, int> = 0>
void only_ints(T x) { std::cout << "float: " << x << "\n"; }

// --- std::conditional ---
template <bool BigMode>
using Storage = std::conditional_t<BigMode, double, float>;

// --- std::decay removes cv, refs, converts arrays/functions to pointers ---
static_assert(std::is_same_v<std::decay_t<const int&>, int>);
static_assert(std::is_same_v<std::decay_t<int[5]>,     int*>);

// --- type_identity (C++20) stops deduction ---
template <typename T>
void no_deduction(T a, std::type_identity_t<T> b) {
    std::cout << a + b << "\n";
}

int main() {
    std::cout << "--- int ---\n";
    describe_type<int>();

    std::cout << "--- const int& ---\n";
    show_transforms<const int&>();

    only_ints(42);
    only_ints(3.14);

    Storage<true> big = 3.14;
    Storage<false> small = 3.14f;
    std::cout << "big=" << sizeof(big) << " small=" << sizeof(small) << "\n";

    // std::invoke_result — query what a callable returns
    auto lambda = [](int x) { return x * 2.0; };
    using R = std::invoke_result_t<decltype(lambda), int>;
    std::cout << "lambda returns double: " << std::is_same_v<R, double> << "\n";

    // std::common_type
    using C = std::common_type_t<int, double, float>;
    std::cout << "common_type is double: " << std::is_same_v<C, double> << "\n";

    no_deduction(1, 2);  // b is type_identity_t<int> — no deduction for b, forced to int

    return 0;
}
