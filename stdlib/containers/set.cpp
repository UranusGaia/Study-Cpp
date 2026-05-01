#include <algorithm>
#include <iostream>
#include <iterator>
#include <set>
#include <unordered_set>
#include <string>
#include <vector>

int main() {
    // --- std::set (sorted, unique keys, O(log n)) ---
    std::set<int> s{5, 3, 8, 1, 3, 5, 9};  // duplicates silently dropped
    std::cout << "set: ";
    for (int x : s) std::cout << x << " ";
    std::cout << "\n";

    auto [it, ok] = s.insert(4);
    std::cout << "insert 4: " << (ok ? "new" : "already existed") << "\n";
    s.insert(3);  // no-op
    std::cout << "after insert(3), size=" << s.size() << "\n";

    // lower_bound / upper_bound — O(log n)
    auto lb = s.lower_bound(4);  // first element >= 4
    auto ub = s.upper_bound(7);  // first element >  7
    std::cout << "[ 4, 7 ] = ";
    for (auto i = lb; i != ub; ++i) std::cout << *i << " ";
    std::cout << "\n";

    // --- std::multiset — sorted with duplicates ---
    std::multiset<int> ms{3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};
    std::cout << "multiset size: " << ms.size() << "\n";
    std::cout << "count(5): " << ms.count(5) << "\n";
    ms.erase(ms.find(5));  // removes one copy
    std::cout << "after erase one 5, count(5): " << ms.count(5) << "\n";

    // --- std::unordered_set (hash, O(1) avg, unordered) ---
    std::unordered_set<std::string> us{"apple", "banana", "cherry", "apple"};
    std::cout << "unordered_set size: " << us.size() << "\n";
    std::cout << "has 'banana': " << (us.count("banana") > 0) << "\n";  // contains() is C++20

    // Set operations (using sorted vectors + set_intersection etc.)
    std::set<int> a{1, 2, 3, 4, 5};
    std::set<int> b{3, 4, 5, 6, 7};

    std::vector<int> intersection, union_ab, diff;
    std::set_intersection(a.begin(), a.end(), b.begin(), b.end(),
                          std::back_inserter(intersection));
    std::set_union(a.begin(), a.end(), b.begin(), b.end(),
                   std::back_inserter(union_ab));
    std::set_difference(a.begin(), a.end(), b.begin(), b.end(),
                        std::back_inserter(diff));

    auto print = [](auto& name, auto& v) {
        std::cout << name << ": ";
        for (int x : v) std::cout << x << " ";
        std::cout << "\n";
    };
    print("intersection", intersection);
    print("union", union_ab);
    print("a-b", diff);

    return 0;
}
