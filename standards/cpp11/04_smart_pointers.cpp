#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct Node {
    std::string name;
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> prev;  // weak_ptr breaks the ownership cycle

    explicit Node(std::string n) : name(std::move(n)) {
        std::cout << "  Node(" << name << ")\n";
    }
    ~Node() { std::cout << "  ~Node(" << name << ")\n"; }
};

// unique_ptr — sole ownership, zero overhead, non-copyable
void unique_ptr_demo() {
    std::cout << "=== unique_ptr ===\n";

    // Note: make_unique is C++14. In C++11 use: std::unique_ptr<int>(new int(42))
    auto p = std::unique_ptr<int>(new int(42));
    std::cout << "*p = " << *p << "\n";

    // Transfer ownership with std::move
    auto q = std::move(p);
    std::cout << "after move: p is " << (p ? "set" : "null") << "\n";
    std::cout << "*q = " << *q << "\n";

    // unique_ptr as factory return — ownership transferred to caller
    auto make_str = []() { return std::unique_ptr<std::string>(new std::string("hello")); };
    auto s = make_str();
    std::cout << "*s = " << *s << "\n";
}  // q and s destroyed here

// shared_ptr — shared ownership via reference counting
void shared_ptr_demo() {
    std::cout << "=== shared_ptr ===\n";

    auto a = std::make_shared<std::string>("shared");
    {
        auto b = a;  // both point to same object; ref count = 2
        std::cout << "use_count inside scope: " << a.use_count() << "\n";
    }  // b destroyed; ref count = 1
    std::cout << "use_count after scope: " << a.use_count() << "\n";
    std::cout << "*a = " << *a << "\n";
}

// weak_ptr — observer that doesn't extend lifetime
void weak_ptr_demo() {
    std::cout << "=== weak_ptr ===\n";

    auto n1 = std::make_shared<Node>("A");
    auto n2 = std::make_shared<Node>("B");
    n1->next = n2;
    n2->prev = n1;  // weak — no cycle

    // Must lock() to safely access the pointee
    if (auto locked = n2->prev.lock())
        std::cout << "n2->prev = " << locked->name << "\n";
}  // both Nodes destroyed here (no leak)

int main() {
    unique_ptr_demo();
    shared_ptr_demo();
    weak_ptr_demo();
    return 0;
}
