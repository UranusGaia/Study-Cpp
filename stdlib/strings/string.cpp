#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::string s = "Hello, World!";

    // Access
    std::cout << "length=" << s.length() << " [0]=" << s[0] << " back=" << s.back() << "\n";
    std::cout << "substr(7,5)=" << s.substr(7, 5) << "\n";

    // Find
    auto pos = s.find("World");
    std::cout << "find('World')=" << pos << "\n";
    std::cout << "rfind('l')=" << s.rfind('l') << "\n";

    // Compare / starts/ends (C++20)
    std::cout << "starts_with('Hello'): " << s.starts_with("Hello") << "\n";
    std::cout << "ends_with('!'): " << s.ends_with('!') << "\n";
    std::cout << "contains('World'): " << s.contains("World") << "\n";

    // Modify
    std::string t = s;
    t.replace(7, 5, "C++");
    std::cout << "replaced: " << t << "\n";

    t.insert(0, "[");
    t.push_back(']');
    std::cout << "insert/push: " << t << "\n";

    t.erase(0, 1);
    t.pop_back();
    std::cout << "after erase: " << t << "\n";

    // Case conversion (no stdlib function — use transform)
    std::string lower = s;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    std::cout << "lower: " << lower << "\n";

    // Split on delimiter (manual; C++23 adds views::split)
    auto split = [](const std::string& str, char delim) {
        std::vector<std::string> tokens;
        std::istringstream ss(str);
        std::string token;
        while (std::getline(ss, token, delim)) tokens.push_back(token);
        return tokens;
    };

    auto parts = split("one,two,three,four", ',');
    for (const auto& p : parts) std::cout << "[" << p << "] ";
    std::cout << "\n";

    // Number conversions
    int n = std::stoi("42");
    double d = std::stod("3.14");
    std::string ns = std::to_string(n) + " " + std::to_string(d);
    std::cout << "converted: " << ns << "\n";

    // String streams
    std::ostringstream oss;
    oss << "pi=" << 3.14159 << " e=" << 2.71828;
    std::cout << oss.str() << "\n";

    std::istringstream iss("10 20 30");
    int a, b, c;
    iss >> a >> b >> c;
    std::cout << "parsed: " << a << " " << b << " " << c << "\n";

    return 0;
}
