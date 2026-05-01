#include <array>
#include <iostream>
#include <map>
#include <string>
#include <tuple>

struct Point { int x, y, z; };

std::tuple<bool, std::string, int> parse_result() {
    return {true, "OK", 200};
}

int main() {
    // Structured bindings decompose tuples, pairs, arrays, and aggregates
    auto [ok, msg, code] = parse_result();
    std::cout << ok << " " << msg << " " << code << "\n";

    // Decompose a struct
    Point p{1, 2, 3};
    auto [x, y, z] = p;
    std::cout << "x=" << x << " y=" << y << " z=" << z << "\n";

    // Decompose std::array
    std::array<int, 3> arr{10, 20, 30};
    auto [a, b, c] = arr;
    std::cout << a << " " << b << " " << c << "\n";

    // Iterate map with structured binding — much cleaner than .first/.second
    std::map<std::string, int> scores{{"alice", 95}, {"bob", 87}};
    for (const auto& [name, score] : scores)
        std::cout << name << " -> " << score << "\n";

    // Binding by reference allows mutation
    std::map<std::string, int> inventory{{"apples", 5}, {"bananas", 3}};
    for (auto& [item, qty] : inventory) qty *= 2;
    for (const auto& [item, qty] : inventory)
        std::cout << item << ": " << qty << "\n";

    // Insert result check — idiomatic C++17
    auto [it, inserted] = scores.insert({"carol", 92});
    std::cout << (inserted ? "inserted " : "already exists: ") << it->first << "\n";

    return 0;
}
