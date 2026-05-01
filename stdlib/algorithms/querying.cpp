#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v{3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};

    // find / find_if / find_if_not
    auto it = std::find(v.begin(), v.end(), 9);
    std::cout << "find(9) at index " << std::distance(v.begin(), it) << "\n";

    auto first_even = std::find_if(v.begin(), v.end(), [](int x){ return x % 2 == 0; });
    std::cout << "first even: " << *first_even << "\n";

    // count / count_if
    std::cout << "count(5): " << std::count(v.begin(), v.end(), 5) << "\n";
    std::cout << "count evens: " << std::count_if(v.begin(), v.end(), [](int x){ return x%2==0; }) << "\n";

    // any_of / all_of / none_of
    std::cout << "any > 8: " << std::any_of(v.begin(), v.end(), [](int x){ return x > 8; }) << "\n";
    std::cout << "all > 0: " << std::all_of(v.begin(), v.end(), [](int x){ return x > 0; }) << "\n";
    std::cout << "none < 0: " << std::none_of(v.begin(), v.end(), [](int x){ return x < 0; }) << "\n";

    // min_element / max_element / minmax_element
    auto [mn, mx] = std::minmax_element(v.begin(), v.end());
    std::cout << "min=" << *mn << " max=" << *mx << "\n";

    // min / max of values (not iterators)
    std::cout << "min(3,7): " << std::min(3,7) << "\n";
    std::cout << "max of {3,1,4,1,5}: " << std::max({3,1,4,1,5}) << "\n";

    // adjacent_find — first consecutive equal pair
    std::vector<int> seq{1,2,3,3,4,5};
    auto adj = std::adjacent_find(seq.begin(), seq.end());
    if (adj != seq.end()) std::cout << "first dup: " << *adj << "\n";

    // is_sorted / is_partitioned
    std::cout << "v sorted: " << std::is_sorted(v.begin(), v.end()) << "\n";
    std::vector<int> s{1,2,3,4,5};
    std::cout << "s sorted: " << std::is_sorted(s.begin(), s.end()) << "\n";

    // mismatch — finds first differing position
    std::vector<int> x{1,2,3,4,5};
    std::vector<int> y{1,2,9,4,5};
    auto [xi, yi] = std::mismatch(x.begin(), x.end(), y.begin());
    std::cout << "mismatch at: " << *xi << " vs " << *yi << "\n";

    // search (sub-sequence)
    std::vector<int> haystack{1,2,3,4,5,6,7};
    std::vector<int> needle{3,4,5};
    auto pos = std::search(haystack.begin(), haystack.end(),
                           needle.begin(), needle.end());
    std::cout << "needle found at index " << std::distance(haystack.begin(), pos) << "\n";

    return 0;
}
