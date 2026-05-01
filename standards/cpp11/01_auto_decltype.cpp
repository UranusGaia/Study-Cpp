#include <iostream>
#include <map>
#include <string>
#include <typeinfo>
#include <vector>

template <typename T, typename U>
auto add(T a, U b) -> decltype(a + b) {
    return a + b;
}

int main() {
    // auto deduces the type from the initializer
    auto i = 42;
    auto d = 3.14;
    auto s = std::string{"hello"};

    std::cout << "i=" << i << " d=" << d << " s=" << s << "\n";

    // auto with containers avoids verbose iterator types
    std::map<std::string, int> scores{{"alice", 95}, {"bob", 87}, {"carol", 92}};

    for (auto& kv : scores)  // in C++11/14 use .first/.second; C++17 has structured bindings
        std::cout << kv.first << ": " << kv.second << "\n";

    // decltype mirrors the type of an expression without evaluating it
    int x = 10;
    decltype(x) y = 20;  // y is int
    decltype(x + d) z = x + d;  // z is double (promotion)

    std::cout << "decltype(x+d) z = " << z << "\n";

    // Trailing return type — useful when return type depends on parameters
    std::cout << "add(1, 2.5) = " << add(1, 2.5) << "\n";         // double
    std::cout << "add(1u, 2) = " << add(1u, 2) << "\n";           // unsigned

    // auto in range-for avoids copying
    std::vector<std::string> words{"one", "two", "three"};
    for (const auto& w : words)
        std::cout << w << " ";
    std::cout << "\n";

    return 0;
}
