#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>
#include <string>

int main() {
    std::vector<int> v{5, 3, 8, 1, 9, 2, 7, 4, 6};

    // sort — introsort, O(n log n)
    std::sort(v.begin(), v.end());
    std::cout << "sorted:   "; for (int x : v) std::cout << x << " "; std::cout << "\n";

    // stable_sort — preserves relative order of equal elements
    std::vector<std::pair<int,char>> p{{3,'a'},{1,'b'},{3,'c'},{1,'d'}};
    std::stable_sort(p.begin(), p.end(), [](auto& x, auto& y){ return x.first < y.first; });
    for (auto [n, c] : p) std::cout << n << c << " "; std::cout << "\n";

    // partial_sort — only sort the first k elements, O(n log k)
    std::vector<int> w{5,3,8,1,9,2,7,4,6};
    std::partial_sort(w.begin(), w.begin() + 4, w.end());
    std::cout << "partial(4): "; for (int x : w) std::cout << x << " "; std::cout << "\n";

    // nth_element — O(n) rearranges so element at position n is correct
    std::vector<int> ne{5,3,8,1,9,2,7,4,6};
    std::nth_element(ne.begin(), ne.begin() + 4, ne.end());
    std::cout << "median (nth=4): " << ne[4] << "\n";

    // Binary search (requires sorted input)
    std::vector<int> s{1,2,3,4,5,6,7,8,9};
    std::cout << "binary_search(5): " << std::binary_search(s.begin(), s.end(), 5) << "\n";

    auto lb = std::lower_bound(s.begin(), s.end(), 4);
    auto ub = std::upper_bound(s.begin(), s.end(), 6);
    std::cout << "lower_bound(4) = " << *lb << "\n";
    std::cout << "upper_bound(6) = " << *ub << "\n";
    std::cout << "range [4,6]: "; for (auto it = lb; it != ub; ++it) std::cout << *it << " ";
    std::cout << "\n";

    // equal_range returns both at once
    auto [lo, hi] = std::equal_range(s.begin(), s.end(), 5);
    std::cout << "equal_range(5): [" << *lo << ", " << *hi << ")\n";

    return 0;
}
