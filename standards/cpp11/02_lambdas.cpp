#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v{5, 2, 8, 1, 9, 3, 7, 4, 6};

    // Inline predicate — no need for a named functor
    std::sort(v.begin(), v.end(), [](int a, int b) { return a > b; });
    std::cout << "descending: ";
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";

    // Capture by value [=]
    int threshold = 5;
    auto count = std::count_if(v.begin(), v.end(), [threshold](int x) {
        return x > threshold;
    });
    std::cout << "elements > " << threshold << ": " << count << "\n";

    // Capture by reference [&] — modifies the outer variable
    int sum = 0;
    std::for_each(v.begin(), v.end(), [&sum](int x) { sum += x; });
    std::cout << "sum = " << sum << "\n";

    // Mutable lambda — allows modifying value-captured copies
    int counter = 0;
    auto increment = [counter]() mutable { return ++counter; };
    std::cout << increment() << " " << increment() << " " << increment() << "\n";
    std::cout << "original counter still = " << counter << "\n";

    // std::function wraps any callable (lambda, functor, function pointer)
    std::function<int(int, int)> op;
    op = [](int a, int b) { return a + b; };
    std::cout << "op(3,4) = " << op(3, 4) << "\n";
    op = [](int a, int b) { return a * b; };
    std::cout << "op(3,4) = " << op(3, 4) << "\n";

    // Immediately invoked lambda
    auto result = [](int n) {
        int acc = 0;
        for (int i = 1; i <= n; ++i) acc += i;
        return acc;
    }(10);
    std::cout << "sum 1..10 = " << result << "\n";

    return 0;
}
