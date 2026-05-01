#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

int main() {
    // Construction
    std::vector<int> a{1, 2, 3, 4, 5};
    std::vector<int> b(5, 0);       // 5 zeros
    std::vector<int> c(a.begin(), a.begin() + 3);  // from range

    // Capacity vs size
    std::vector<int> v;
    v.reserve(100);  // allocates without changing size
    std::cout << "size=" << v.size() << " capacity=" << v.capacity() << "\n";

    for (int i = 0; i < 10; ++i) v.push_back(i);
    std::cout << "size=" << v.size() << " capacity=" << v.capacity() << "\n";

    // emplace_back constructs in-place (avoids extra copy/move)
    std::vector<std::pair<int, int>> pairs;
    pairs.emplace_back(1, 2);
    pairs.emplace_back(3, 4);

    // Element access
    std::cout << "v[3]  = " << v[3] << "\n";         // no bounds check
    std::cout << "v.at(3) = " << v.at(3) << "\n";    // throws on out-of-range
    std::cout << "front = " << v.front() << "\n";
    std::cout << "back  = " << v.back() << "\n";

    // Modifiers
    v.insert(v.begin() + 2, 99);
    v.erase(v.begin() + 2);
    v.pop_back();

    // Erase-remove idiom (C++17; C++20 has std::erase)
    v.erase(std::remove_if(v.begin(), v.end(), [](int x) { return x % 2 == 0; }),
            v.end());
    std::cout << "odd elements: ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";

    // Numeric algorithms
    std::vector<int> nums{1, 2, 3, 4, 5};
    int total = std::accumulate(nums.begin(), nums.end(), 0);
    std::cout << "sum = " << total << "\n";

    // Resize shrinks or grows (fills new elements with 0)
    nums.resize(8, -1);
    for (int x : nums) std::cout << x << " ";
    std::cout << "\n";

    // 2D vector
    std::vector<std::vector<int>> matrix(3, std::vector<int>(3, 0));
    for (int i = 0; i < 3; ++i) matrix[i][i] = 1;  // identity
    for (auto& row : matrix) {
        for (int x : row) std::cout << x << " ";
        std::cout << "\n";
    }

    return 0;
}
