#include <bit>
#include <cmath>
#include <complex>
#include <iostream>
#include <limits>
#include <numeric>
#include <numbers>  // C++20
#include <random>
#include <valarray>
#include <vector>

int main() {
    // --- numeric limits ---
    std::cout << "int max:    " << std::numeric_limits<int>::max() << "\n";
    std::cout << "double eps: " << std::numeric_limits<double>::epsilon() << "\n";
    std::cout << "double inf: " << std::numeric_limits<double>::infinity() << "\n";
    std::cout << "double nan: " << std::numeric_limits<double>::quiet_NaN() << "\n";

    // --- mathematical constants (C++20 <numbers>) ---
    std::cout << "pi  = " << std::numbers::pi << "\n";
    std::cout << "e   = " << std::numbers::e << "\n";
    std::cout << "phi = " << std::numbers::phi << "\n";

    // --- <cmath> ---
    std::cout << "sqrt(2)   = " << std::sqrt(2.0) << "\n";
    std::cout << "pow(2,10) = " << std::pow(2.0, 10.0) << "\n";
    std::cout << "log(e)    = " << std::log(std::numbers::e) << "\n";
    std::cout << "hypot(3,4)= " << std::hypot(3.0, 4.0) << "\n";
    std::cout << "lerp(0,1,0.5)= " << std::lerp(0.0, 1.0, 0.5) << "\n";  // C++20

    // --- <numeric> algorithms ---
    std::vector<int> v{1, 2, 3, 4, 5};
    std::cout << "gcd(12,8)   = " << std::gcd(12, 8) << "\n";
    std::cout << "lcm(12,8)   = " << std::lcm(12, 8) << "\n";
    std::cout << "midpoint(3,7)= " << std::midpoint(3, 7) << "\n";  // C++20

    std::vector<int> prefix(v.size());
    std::inclusive_scan(v.begin(), v.end(), prefix.begin());
    std::cout << "inclusive_scan: ";
    for (int x : prefix) std::cout << x << " "; std::cout << "\n";

    std::exclusive_scan(v.begin(), v.end(), prefix.begin(), 0);
    std::cout << "exclusive_scan: ";
    for (int x : prefix) std::cout << x << " "; std::cout << "\n";

    // --- random number generation ---
    std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<int> dist{1, 6};
    std::cout << "dice rolls: ";
    for (int i = 0; i < 10; ++i) std::cout << dist(rng) << " ";
    std::cout << "\n";

    std::normal_distribution<double> norm{0.0, 1.0};
    double sum = 0;
    for (int i = 0; i < 10000; ++i) sum += norm(rng);
    std::cout << "normal mean (~0): " << sum / 10000.0 << "\n";

    // --- complex ---
    std::complex<double> z1{3.0, 4.0};
    std::cout << "|z1| = " << std::abs(z1) << "\n";  // 5.0
    std::complex<double> z2{1.0, -1.0};
    std::cout << "z1*z2 = " << z1 * z2 << "\n";

    // --- bit operations (C++20) ---
    unsigned x = 0b10110100u;
    std::cout << "popcount: " << std::popcount(x) << "\n";
    std::cout << "countl_zero: " << std::countl_zero(x) << "\n";
    std::cout << "rotl(x,1): " << std::rotl(x, 1) << "\n";
    std::cout << "has_single_bit(8): " << std::has_single_bit(8u) << "\n";
    std::cout << "bit_ceil(5): " << std::bit_ceil(5u) << "\n";

    return 0;
}
