#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct Node {
    std::string val;
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> prev;  // non-owning back-link — breaks ref-count cycle

    explicit Node(std::string v) : val(std::move(v)) {
        std::cout << "  Node(" << val << ")\n";
    }
    ~Node() { std::cout << "  ~Node(" << val << ")\n"; }
};

void shared_basics() {
    std::cout << "=== shared basics ===\n";

    auto p1 = std::make_shared<std::string>("hello");
    std::cout << "count after create: " << p1.use_count() << "\n";
    {
        auto p2 = p1;    // shares ownership
        auto p3 = p1;
        std::cout << "count with 3 owners: " << p1.use_count() << "\n";
    }
    std::cout << "count after scope: " << p1.use_count() << "\n";
}

void enable_shared_from_this_demo() {
    std::cout << "=== enable_shared_from_this ===\n";

    // Needed when an object wants to create a shared_ptr to itself.
    struct Task : std::enable_shared_from_this<Task> {
        std::string name;
        explicit Task(std::string n) : name(std::move(n)) {}

        std::shared_ptr<Task> get_self() {
            return shared_from_this();  // safe — does not create a 2nd control block
        }
    };

    auto t = std::make_shared<Task>("work");
    auto self = t->get_self();
    std::cout << "count: " << t.use_count() << "\n";  // 2
}

void weak_ptr_demo() {
    std::cout << "=== weak_ptr ===\n";

    auto n1 = std::make_shared<Node>("A");
    auto n2 = std::make_shared<Node>("B");
    n1->next = n2;
    n2->prev = n1;  // weak — doesn't keep A alive

    // lock() returns a shared_ptr (null if expired)
    if (auto back = n2->prev.lock())
        std::cout << "B's prev = " << back->val << "\n";

    n1.reset();  // ref count of A drops to 0 — destroyed
    std::cout << "A expired: " << n2->prev.expired() << "\n";
}

void aliasing_demo() {
    std::cout << "=== aliasing constructor ===\n";

    // Aliasing: manage lifetime of the outer object but point to an inner member
    struct Outer { int data[4]{1,2,3,4}; };

    auto outer = std::make_shared<Outer>();
    std::shared_ptr<int> elem{outer, &outer->data[2]};  // points to data[2], keeps Outer alive

    outer.reset();  // Outer not destroyed yet because elem holds a ref
    std::cout << "elem = " << *elem << "\n";  // safe: 3
}

int main() {
    shared_basics();
    enable_shared_from_this_demo();
    weak_ptr_demo();
    aliasing_demo();
    return 0;
}
