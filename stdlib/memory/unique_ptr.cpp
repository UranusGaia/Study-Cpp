#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct Resource {
    std::string name;
    explicit Resource(std::string n) : name(std::move(n)) {
        std::cout << "  + " << name << "\n";
    }
    ~Resource() { std::cout << "  - " << name << "\n"; }
    void use() const { std::cout << "  using " << name << "\n"; }
};

// Factory returning unique_ptr — caller gets sole ownership
std::unique_ptr<Resource> make(std::string name) {
    return std::make_unique<Resource>(std::move(name));
}

// Accept by raw pointer — function doesn't own it (observing)
void observe(const Resource* r) {
    if (r) r->use();
}

// Accept unique_ptr by value — function takes ownership
void consume(std::unique_ptr<Resource> r) {
    r->use();
    // r destroyed here
}

int main() {
    // Basic creation and automatic destruction
    {
        auto r = make("basic");
        observe(r.get());
    }  // destroyed here

    // Transfer ownership — source becomes null
    auto a = make("a");
    auto b = std::move(a);
    std::cout << "a is null: " << (a == nullptr) << "\n";
    b->use();

    // Pass to consuming function
    consume(std::move(b));
    std::cout << "b is null: " << (b == nullptr) << "\n";

    // Unique_ptr with custom deleter
    auto file_deleter = [](FILE* f) {
        if (f) { std::cout << "  closing file\n"; fclose(f); }
    };
    // (open /dev/null so this always works)
    std::unique_ptr<FILE, decltype(file_deleter)> file{
        fopen("/dev/null", "w"), file_deleter
    };

    // Array form
    auto arr = std::make_unique<int[]>(5);
    for (int i = 0; i < 5; ++i) arr[i] = i * 10;
    for (int i = 0; i < 5; ++i) std::cout << arr[i] << " ";
    std::cout << "\n";

    // In containers — vector of unique_ptrs (polymorphism without slicing)
    struct Animal { virtual ~Animal() = default; virtual void speak() const = 0; };
    struct Dog : Animal { void speak() const override { std::cout << "woof\n"; } };
    struct Cat : Animal { void speak() const override { std::cout << "meow\n"; } };

    std::vector<std::unique_ptr<Animal>> zoo;
    zoo.push_back(std::make_unique<Dog>());
    zoo.push_back(std::make_unique<Cat>());
    zoo.push_back(std::make_unique<Dog>());
    for (const auto& a : zoo) a->speak();

    return 0;
}
