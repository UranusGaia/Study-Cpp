#include <iostream>
#include <string>
#include <tuple>
#include <utility>

// Return multiple values via tuple
std::tuple<int, double, std::string> multi_return() {
    return {42, 3.14, "hello"};
}

// Apply a function to all tuple elements
template <typename Tuple, typename F, std::size_t... I>
void apply_impl(Tuple&& t, F&& f, std::index_sequence<I...>) {
    (f(std::get<I>(t)), ...);
}

template <typename Tuple, typename F>
void for_each_in_tuple(Tuple&& t, F&& f) {
    apply_impl(std::forward<Tuple>(t),
               std::forward<F>(f),
               std::make_index_sequence<std::tuple_size_v<std::decay_t<Tuple>>>{});
}

int main() {
    // pair — two elements, often map key/value or insert result
    std::pair<std::string, int> p{"answer", 42};
    std::cout << p.first << " = " << p.second << "\n";

    auto p2 = std::make_pair("pi", 3.14);
    auto [key, val] = p2;  // structured binding
    std::cout << key << " = " << val << "\n";

    // Comparisons on pair are lexicographic
    std::cout << (std::make_pair(1, 2) < std::make_pair(1, 3)) << "\n";
    std::cout << (std::make_pair(2, 0) > std::make_pair(1, 9)) << "\n";

    // tuple — N elements, heterogeneous
    auto t = std::make_tuple(1, 2.5, std::string("hi"), 'x');
    std::cout << std::get<0>(t) << " " << std::get<2>(t) << "\n";

    // Structured binding for tuple (3 elements matching the return type)
    auto [n, d, s] = multi_return();
    std::cout << n << " " << d << " " << s << "\n";

    // std::tie — bind to existing variables (also useful for lexicographic compare)
    int a; double b; std::string str;
    std::tie(a, b, str) = multi_return();
    std::cout << a << " " << b << " " << str << "\n";

    // std::tie for comparison (sort key trick)
    struct Record { int id; std::string name; int score; };
    Record r1{1, "alice", 90}, r2{2, "bob", 85};
    auto key_of = [](const Record& r) { return std::tie(r.score, r.name); };
    std::cout << "r1 > r2 by (score,name): " << (key_of(r1) > key_of(r2)) << "\n";

    // tuple_cat — concatenate tuples
    auto combined = std::tuple_cat(std::make_tuple(1, 2), std::make_tuple(3.0, "end"));
    for_each_in_tuple(combined, [](const auto& x) { std::cout << x << " "; });
    std::cout << "\n";

    // std::apply — call a function with tuple elements as arguments
    auto add3 = [](int x, int y, int z) { return x + y + z; };
    auto result = std::apply(add3, std::make_tuple(10, 20, 30));
    std::cout << "apply: " << result << "\n";

    return 0;
}
