#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Rule of Three: if you define any of these, define all three.
class Buffer {
public:
    explicit Buffer(std::size_t size)
        : data_(new int[size]), size_(size) {}

    ~Buffer() { delete[] data_; }

    Buffer(const Buffer& other)
        : data_(new int[other.size_]), size_(other.size_) {
        std::copy(other.data_, other.data_ + size_, data_);
    }

    Buffer& operator=(const Buffer& other) {
        if (this != &other) {
            delete[] data_;
            size_ = other.size_;
            data_ = new int[size_];
            std::copy(other.data_, other.data_ + size_, data_);
        }
        return *this;
    }

    int& operator[](std::size_t i) { return data_[i]; }
    const int& operator[](std::size_t i) const { return data_[i]; }
    std::size_t size() const { return size_; }

private:
    int* data_;
    std::size_t size_;
};

// Function template
template <typename T>
T clamp(T value, T lo, T hi) {
    if (value < lo) return lo;
    if (value > hi) return hi;
    return value;
}

// Functor (pre-lambda callback pattern)
struct GreaterThan {
    explicit GreaterThan(int threshold) : threshold_(threshold) {}
    bool operator()(int x) const { return x > threshold_; }
    int threshold_;
};

int main() {
    // Vectors + STL algorithms
    std::vector<int> nums;
    for (int i = 5; i >= 1; --i) nums.push_back(i * 3);

    std::sort(nums.begin(), nums.end());

    std::cout << "sorted: ";
    for (std::size_t i = 0; i < nums.size(); ++i)
        std::cout << nums[i] << " ";
    std::cout << "\n";

    int count = static_cast<int>(
        std::count_if(nums.begin(), nums.end(), GreaterThan(8)));
    std::cout << "elements > 8: " << count << "\n";

    // Templates
    std::cout << "clamp(15, 0, 10) = " << clamp(15, 0, 10) << "\n";
    std::cout << "clamp(3.5, 0.0, 1.0) = " << clamp(3.5, 0.0, 1.0) << "\n";

    // RAII: Buffer is cleaned up automatically when it goes out of scope
    Buffer buf(4);
    for (std::size_t i = 0; i < buf.size(); ++i) buf[i] = static_cast<int>(i * 10);
    std::cout << "buf: ";
    for (std::size_t i = 0; i < buf.size(); ++i) std::cout << buf[i] << " ";
    std::cout << "\n";

    // Deep copy via copy constructor
    Buffer buf2 = buf;
    buf2[0] = 999;
    std::cout << "buf[0] after modifying copy: " << buf[0] << "\n"; // still 0

    return 0;
}
