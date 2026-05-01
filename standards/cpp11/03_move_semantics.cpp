#include <iostream>
#include <string>
#include <utility>
#include <vector>

class HeavyResource {
public:
    explicit HeavyResource(std::string name, std::size_t size)
        : name_(std::move(name)), data_(new int[size]), size_(size) {
        std::cout << "  construct  " << name_ << "\n";
    }

    ~HeavyResource() {
        if (data_) std::cout << "  destruct   " << name_ << "\n";
        delete[] data_;
    }

    // Copy: allocates new memory — expensive
    HeavyResource(const HeavyResource& other)
        : name_(other.name_ + "(copy)"), data_(new int[other.size_]), size_(other.size_) {
        std::cout << "  copy       " << other.name_ << "\n";
    }

    // Move: steals the pointer — O(1) regardless of size
    HeavyResource(HeavyResource&& other) noexcept
        : name_(std::move(other.name_)), data_(other.data_), size_(other.size_) {
        other.data_ = nullptr;
        other.size_ = 0;
        std::cout << "  move       " << name_ << "\n";
    }

    HeavyResource& operator=(HeavyResource&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            name_ = std::move(other.name_);
            data_ = other.data_;
            size_ = other.size_;
            other.data_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    const std::string& name() const { return name_; }

private:
    std::string name_;
    int* data_;
    std::size_t size_;
};

HeavyResource make_resource() {
    HeavyResource r{"factory", 1024};
    return r;  // NRVO / move on return
}

// Perfect forwarding: preserves value category of argument
template <typename T>
void wrapper(T&& arg) {
    HeavyResource r{std::forward<T>(arg)};
    std::cout << "  wrapper got: " << r.name() << "\n";
}

int main() {
    std::cout << "--- explicit move ---\n";
    HeavyResource a{"a", 64};
    HeavyResource b{std::move(a)};  // a is now hollow

    std::cout << "--- factory (NRVO) ---\n";
    HeavyResource c = make_resource();

    std::cout << "--- vector reallocation uses move ---\n";
    std::vector<HeavyResource> vec;
    vec.reserve(2);
    vec.emplace_back("v1", 16);
    vec.emplace_back("v2", 16);

    std::cout << "--- perfect forwarding ---\n";
    HeavyResource src{"src", 8};
    wrapper(std::move(src));         // moves into wrapper
    wrapper(HeavyResource{"tmp", 8}); // moves rvalue

    return 0;
}
