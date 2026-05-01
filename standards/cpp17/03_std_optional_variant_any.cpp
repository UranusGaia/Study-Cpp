#include <any>
#include <cmath>
#include <iostream>
#include <optional>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

// --- optional ---
std::optional<int> safe_divide(int a, int b) {
    if (b == 0) return std::nullopt;
    return a / b;
}

// --- variant: types must be declared before use in std::variant ---
struct Circle    { double radius; };
struct Rectangle { double w, h; };
struct Triangle  { double base, height; };

using Shape = std::variant<Circle, Rectangle, Triangle>;

double area(const Shape& s) {
    return std::visit([](const auto& shape) -> double {
        using T = std::decay_t<decltype(shape)>;
        if constexpr (std::is_same_v<T, Circle>)
            return 3.14159 * shape.radius * shape.radius;
        else if constexpr (std::is_same_v<T, Rectangle>)
            return shape.w * shape.h;
        else
            return 0.5 * shape.base * shape.height;
    }, s);
}

int main() {
    // optional
    auto r1 = safe_divide(10, 2);
    auto r2 = safe_divide(10, 0);

    std::cout << "10/2 = " << r1.value_or(-1) << "\n";
    std::cout << "10/0 = " << r2.value_or(-1) << "\n";

    // Chaining with optional (manual, and_then is C++23)
    std::optional<std::string> name = "alice";
    if (name) std::cout << "name length: " << name->size() << "\n";

    // Monadic chaining (C++23) — available on GCC 13 with -std=c++23
    // auto doubled = r1.transform([](int v) { return v * 2; });

    // variant — type-safe union, always holds exactly one alternative
    std::vector<Shape> shapes{
        Circle{5.0},
        Rectangle{3.0, 4.0},
        Triangle{6.0, 8.0}
    };
    for (const auto& s : shapes)
        std::cout << "area = " << area(s) << "\n";

    // std::get<T> extracts by type (throws if wrong alternative)
    Shape c = Circle{1.0};
    std::cout << "is Circle: " << std::holds_alternative<Circle>(c) << "\n";
    std::cout << "radius: " << std::get<Circle>(c).radius << "\n";

    // std::get_if returns pointer (null if wrong type) — safe alternative
    if (auto* circ = std::get_if<Circle>(&c))
        std::cout << "get_if radius: " << circ->radius << "\n";

    // any — type-erased container
    std::any val = 42;
    std::cout << "any int: " << std::any_cast<int>(val) << "\n";
    val = std::string("now a string");
    std::cout << "any str: " << std::any_cast<std::string>(val) << "\n";
    std::cout << "type: " << val.type().name() << "\n";

    return 0;
}
