#include <algorithm>
#include <compare>
#include <iostream>
#include <string>
#include <vector>

// <=> (spaceship operator) generates all 6 comparisons from one definition.
struct Version {
    int major, minor, patch;

    // Defaulted: compiler generates member-by-member lexicographic comparison
    auto operator<=>(const Version&) const = default;
};

// Custom ordering: compare by magnitude, not member-by-member
struct Vec2 {
    double x, y;

    double magnitude2() const { return x*x + y*y; }

    std::partial_ordering operator<=>(const Vec2& other) const {
        return magnitude2() <=> other.magnitude2();
    }

    bool operator==(const Vec2& other) const {
        return x == other.x && y == other.y;
    }
};

int main() {
    Version v1{1, 2, 3};
    Version v2{1, 3, 0};
    Version v3{1, 2, 3};

    // All operators derived from <=>
    std::cout << "v1 < v2:  " << (v1 < v2) << "\n";
    std::cout << "v1 > v2:  " << (v1 > v2) << "\n";
    std::cout << "v1 == v3: " << (v1 == v3) << "\n";
    std::cout << "v1 <= v3: " << (v1 <= v3) << "\n";

    // The comparison category tells you what operations are valid
    auto cmp = v1 <=> v2;
    if (cmp < 0)       std::cout << "v1 is less than v2\n";
    else if (cmp > 0)  std::cout << "v1 is greater than v2\n";
    else               std::cout << "v1 equals v2\n";

    // std::strong_ordering for integers — total order with equality
    auto int_cmp = 5 <=> 7;
    std::cout << "5 <=> 7 is less: " << (int_cmp < 0) << "\n";

    // Sort versions
    std::vector<Version> versions{{2,0,0},{1,5,0},{1,0,1},{2,0,1}};
    std::sort(versions.begin(), versions.end());
    for (auto [maj, min, pat] : versions)
        std::cout << maj << "." << min << "." << pat << "\n";

    return 0;
}
