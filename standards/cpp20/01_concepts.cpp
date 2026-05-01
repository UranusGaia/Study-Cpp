#include <concepts>
#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

// Named concept — reusable constraint
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <typename T>
concept Printable = requires(T t) {
    { std::cout << t } -> std::same_as<std::ostream&>;
};

// Compound concept
template <typename T>
concept PrintableNumeric = Numeric<T> && Printable<T>;

// Constrained function template — cleaner than SFINAE
template <Numeric T>
T square(T x) { return x * x; }

// requires clause inline
template <typename T>
    requires std::copyable<T> && Printable<T>
void print_twice(T val) {
    std::cout << val << " " << val << "\n";
}

// Abbreviated template syntax with auto
void print_numeric(Numeric auto x) {
    std::cout << "numeric: " << x << "\n";
}

// Concept as return-type constraint
template <typename T>
Numeric auto doubled(T x) requires Numeric<T> {
    return x * 2;
}

// Custom concept with multiple requirements
template <typename Container>
concept SizedRange = requires(Container c) {
    { c.size() } -> std::convertible_to<std::size_t>;
    { c.begin() } -> std::input_or_output_iterator;
    { c.end() };
};

template <SizedRange C>
void print_container(const C& c) {
    std::cout << "[size=" << c.size() << "] ";
    for (const auto& x : c) std::cout << x << " ";
    std::cout << "\n";
}

int main() {
    std::cout << "square(5) = " << square(5) << "\n";
    std::cout << "square(2.5) = " << square(2.5) << "\n";
    // square("hello"); // compile error: "hello" doesn't satisfy Numeric

    print_twice(42);
    print_twice(std::string("hi"));

    print_numeric(100);
    print_numeric(3.14f);

    std::cout << "doubled(7) = " << doubled(7) << "\n";

    std::vector<int> v{1, 2, 3, 4, 5};
    print_container(v);

    return 0;
}
