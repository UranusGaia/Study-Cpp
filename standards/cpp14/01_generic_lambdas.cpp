#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// C++14: auto parameters in lambdas make them effectively function templates
auto add = [](auto a, auto b) { return a + b; };

// C++14: variable templates
template <typename T>
constexpr T pi = T(3.14159265358979323846);

// C++14: decltype(auto) — deduces reference/value exactly as written
decltype(auto) front_of(std::vector<int>& v) {
    return v.front();  // returns int& (not a copy)
}

// C++14: relaxed constexpr — loops and local variables allowed
constexpr int sum_up_to(int n) {
    int s = 0;
    for (int i = 1; i <= n; ++i) s += i;
    return s;
}

int main() {
    // Generic lambda works with any comparable type
    std::cout << add(1, 2) << "\n";
    std::cout << add(1.5, 2.5) << "\n";
    std::cout << add(std::string("foo"), "bar") << "\n";

    // Variable templates
    std::cout << "pi<float>  = " << pi<float> << "\n";
    std::cout << "pi<double> = " << pi<double> << "\n";

    // decltype(auto) returning a reference
    std::vector<int> v{10, 20, 30};
    front_of(v) = 99;  // assigns through the reference
    std::cout << "v[0] = " << v[0] << "\n";

    // Relaxed constexpr
    static_assert(sum_up_to(10) == 55, "sum 1..10 must be 55");
    std::cout << "sum 1..10 = " << sum_up_to(10) << "\n";

    // C++14: make_unique (was missing from C++11 by oversight)
    auto p = std::make_unique<std::string>("unique");
    std::cout << *p << "\n";

    // Generic lambda with a sort
    std::vector<std::string> words{"banana", "apple", "cherry"};
    std::sort(words.begin(), words.end(),
              [](const auto& a, const auto& b) { return a < b; });
    for (const auto& w : words) std::cout << w << " ";
    std::cout << "\n";

    // C++14: lambda capture with initializer (init-capture)
    int offset = 10;
    auto shifted = [base = offset * 2](int x) { return x + base; };
    std::cout << "shifted(5) = " << shifted(5) << "\n";

    return 0;
}
