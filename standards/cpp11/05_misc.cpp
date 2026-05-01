#include <cassert>
#include <initializer_list>
#include <iostream>
#include <string>
#include <vector>

// nullptr replaces NULL / 0 as the null pointer constant
void accept_ptr(int*)  { std::cout << "pointer overload\n"; }
void accept_ptr(int)   { std::cout << "int overload\n"; }

// constexpr — evaluated at compile time
constexpr int factorial(int n) {
    return n <= 1 ? 1 : n * factorial(n - 1);
}

// Strongly-typed enum — no implicit int conversion, scoped names
enum class Direction { North, South, East, West };

std::string direction_name(Direction d) {
    switch (d) {
        case Direction::North: return "North";
        case Direction::South: return "South";
        case Direction::East:  return "East";
        case Direction::West:  return "West";
    }
    return "unknown";
}

// Variadic template — accepts any number of arguments of any type
template <typename T>
void print_all(T&& val) { std::cout << val << "\n"; }

template <typename T, typename... Rest>
void print_all(T&& first, Rest&&... rest) {
    std::cout << first << " ";
    print_all(std::forward<Rest>(rest)...);
}

// Initializer list constructor
class IntSet {
public:
    IntSet(std::initializer_list<int> init) : data_(init) {}
    void print() const {
        for (int x : data_) std::cout << x << " ";
        std::cout << "\n";
    }
private:
    std::vector<int> data_;
};

int main() {
    // nullptr
    accept_ptr(nullptr);    // unambiguously calls pointer overload
    // accept_ptr(NULL);    // ambiguous in older code

    // constexpr (computed at compile time)
    constexpr int f5 = factorial(5);
    static_assert(f5 == 120, "factorial(5) must be 120");
    std::cout << "5! = " << f5 << "\n";

    // enum class
    Direction d = Direction::East;
    std::cout << "direction: " << direction_name(d) << "\n";

    // Variadic template
    print_all(1, 2.5, "hello", 'x');

    // Initializer list
    IntSet s{10, 20, 30, 40, 50};
    s.print();

    // Range-based for with index workaround
    std::vector<std::string> fruits{"apple", "banana", "cherry"};
    for (const auto& f : fruits)
        std::cout << f << "\n";

    return 0;
}
