#include <any>
#include <cmath>
#include <iostream>
#include <optional>
#include <string>
#include <variant>
#include <vector>

// --- optional ---
std::optional<double> safe_sqrt(double x) {
    if (x < 0) return std::nullopt;
    return std::sqrt(x);
}

// Chaining: if any step returns nullopt the whole chain short-circuits
std::optional<int> parse_int(const std::string& s) {
    try { return std::stoi(s); }
    catch (...) { return std::nullopt; }
}

// --- variant ---
using JsonValue = std::variant<
    std::nullptr_t,
    bool,
    int,
    double,
    std::string
>;

std::string json_type(const JsonValue& v) {
    return std::visit([](const auto& val) -> std::string {
        using T = std::decay_t<decltype(val)>;
        if constexpr (std::is_same_v<T, std::nullptr_t>) return "null";
        else if constexpr (std::is_same_v<T, bool>)   return "bool";
        else if constexpr (std::is_same_v<T, int>)    return "int";
        else if constexpr (std::is_same_v<T, double>) return "double";
        else                                           return "string";
    }, v);
}

int main() {
    // optional
    for (double x : {4.0, -1.0, 9.0}) {
        auto r = safe_sqrt(x);
        std::cout << "sqrt(" << x << ") = "
                  << (r ? std::to_string(*r) : "undefined") << "\n";
    }

    // value_or — default when empty
    std::optional<int> n;
    std::cout << "n.value_or(42) = " << n.value_or(42) << "\n";

    // Monadic chaining: and_then/transform are C++23 optional methods.
    // In C++17, chain with if:
    auto parsed = parse_int("123");
    std::optional<int> result;
    if (parsed && *parsed > 0) result = *parsed * 2;
    std::cout << "chained: " << result.value_or(-1) << "\n";

    // variant
    std::vector<JsonValue> values{
        nullptr, true, 42, 3.14, std::string("hello")
    };
    for (const auto& v : values)
        std::cout << json_type(v) << "\n";

    // index() and holds_alternative
    JsonValue jv = std::string("world");
    std::cout << "index: " << jv.index() << "\n";
    std::cout << "holds string: " << std::holds_alternative<std::string>(jv) << "\n";

    // std::get throws std::bad_variant_access if wrong type
    std::cout << "value: " << std::get<std::string>(jv) << "\n";

    // std::get_if returns pointer (null if wrong type) — safe alternative to get
    if (auto* s = std::get_if<std::string>(&jv))
        std::cout << "get_if: " << *s << "\n";

    // any
    std::any a = 42;
    std::cout << "any int: " << std::any_cast<int>(a) << "\n";
    a = std::string("now a string");
    std::cout << "any str: " << std::any_cast<std::string>(a) << "\n";
    a.reset();
    std::cout << "any has value: " << a.has_value() << "\n";

    return 0;
}
