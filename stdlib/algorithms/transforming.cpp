#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
#include <string>

int main() {
    std::vector<int> v{1, 2, 3, 4, 5};

    // transform — apply function element-wise
    std::vector<int> squares(v.size());
    std::transform(v.begin(), v.end(), squares.begin(),
                   [](int x) { return x * x; });
    std::cout << "squares: "; for (int x : squares) std::cout << x << " "; std::cout << "\n";

    // Binary transform — combines two ranges
    std::vector<int> a{1,2,3}, b{10,20,30}, sums(3);
    std::transform(a.begin(), a.end(), b.begin(), sums.begin(), std::plus<int>{});
    std::cout << "a+b: "; for (int x : sums) std::cout << x << " "; std::cout << "\n";

    // for_each
    int total = 0;
    std::for_each(v.begin(), v.end(), [&total](int x){ total += x; });
    std::cout << "sum = " << total << "\n";

    // copy_if / remove_if
    std::vector<int> evens;
    std::copy_if(v.begin(), v.end(), std::back_inserter(evens),
                 [](int x){ return x % 2 == 0; });
    std::cout << "evens: "; for (int x : evens) std::cout << x << " "; std::cout << "\n";

    // replace / replace_if
    std::vector<int> r{1,2,3,4,5};
    std::replace_if(r.begin(), r.end(), [](int x){ return x % 2 == 0; }, 0);
    std::cout << "odd-only: "; for (int x : r) std::cout << x << " "; std::cout << "\n";

    // fill / iota / generate
    std::vector<int> f(5);
    std::fill(f.begin(), f.end(), 7);
    std::cout << "fill(7): "; for (int x : f) std::cout << x << " "; std::cout << "\n";

    std::iota(f.begin(), f.end(), 1);
    std::cout << "iota: "; for (int x : f) std::cout << x << " "; std::cout << "\n";

    int n = 0;
    std::generate(f.begin(), f.end(), [&n]{ return n += 10; });
    std::cout << "generate: "; for (int x : f) std::cout << x << " "; std::cout << "\n";

    // accumulate / reduce
    int product = std::accumulate(v.begin(), v.end(), 1, std::multiplies<int>{});
    std::cout << "product = " << product << "\n";

    // inner_product (dot product)
    int dot = std::inner_product(a.begin(), a.end(), b.begin(), 0);
    std::cout << "dot(a,b) = " << dot << "\n";

    // partial_sum (prefix sums)
    std::vector<int> prefix(v.size());
    std::partial_sum(v.begin(), v.end(), prefix.begin());
    std::cout << "prefix sums: "; for (int x : prefix) std::cout << x << " "; std::cout << "\n";

    // adjacent_difference
    std::vector<int> diffs(v.size());
    std::adjacent_difference(v.begin(), v.end(), diffs.begin());
    std::cout << "adj_diff: "; for (int x : diffs) std::cout << x << " "; std::cout << "\n";

    return 0;
}
