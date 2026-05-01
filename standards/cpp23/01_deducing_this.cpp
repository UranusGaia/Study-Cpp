// Deducing `this` (P0847R7) requires GCC 14+, Clang 18+, or MSVC 19.32+.
// On older compilers this file prints a message and exits cleanly.

#include <iostream>
#include <string>

#if defined(__cpp_explicit_this_parameter)

struct Widget {
    std::string name;

    template <typename Self>
    auto& get_name(this Self&& self) {
        return self.name;
    }
};

struct BuilderBase {
    int x = 0, y = 0;

    template <typename Self>
    Self& set_x(this Self& self, int v) { self.x = v; return self; }

    template <typename Self>
    Self& set_y(this Self& self, int v) { self.y = v; return self; }
};

struct ColoredBuilder : BuilderBase {
    int color = 0;
    ColoredBuilder& set_color(int c) { color = c; return *this; }
};

int main() {
    Widget w{"hello"};
    w.get_name() = "world";
    const Widget cw{"const"};
    std::cout << w.get_name() << "\n";
    std::cout << cw.get_name() << "\n";

    auto result = ColoredBuilder{}
        .set_x(10)
        .set_y(20)
        .set_color(0xFF0000);

    std::cout << "x=" << result.x << " y=" << result.y
              << " color=" << result.color << "\n";
    return 0;
}

#else

int main() {
    std::cout << "Deducing this (C++23 P0847R7) is not supported by this compiler.\n";
    std::cout << "Requires: GCC 14+, Clang 18+, or MSVC 19.32+\n";
    return 0;
}

#endif
