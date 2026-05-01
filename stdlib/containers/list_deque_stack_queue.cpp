#include <deque>
#include <iostream>
#include <list>
#include <queue>
#include <stack>
#include <string>

int main() {
    // --- std::list (doubly-linked, O(1) insert/erase anywhere) ---
    std::list<int> lst{1, 2, 3, 4, 5};
    lst.push_front(0);
    lst.push_back(6);

    auto mid = std::next(lst.begin(), 3);
    lst.insert(mid, 99);  // O(1) once you have the iterator

    lst.remove(99);  // removes all matching elements

    // splice — move elements between lists in O(1)
    std::list<int> other{10, 20, 30};
    lst.splice(lst.end(), other);  // other is now empty
    std::cout << "list: ";
    for (int x : lst) std::cout << x << " ";
    std::cout << "\n";

    // sort + unique (list has its own sort, O(n log n) without random access)
    std::list<int> dup{3, 1, 4, 1, 5, 9, 2, 6, 5};
    dup.sort();
    dup.unique();
    std::cout << "sorted unique: ";
    for (int x : dup) std::cout << x << " ";
    std::cout << "\n";

    // --- std::deque (double-ended queue, O(1) at both ends) ---
    std::deque<int> dq{3, 4, 5};
    dq.push_front(2);
    dq.push_front(1);
    dq.push_back(6);
    std::cout << "deque: ";
    for (int x : dq) std::cout << x << " ";
    std::cout << "\n";

    // --- std::stack (LIFO adapter, backed by deque by default) ---
    std::stack<std::string> stk;
    stk.push("first");
    stk.push("second");
    stk.push("third");
    std::cout << "stack (LIFO): ";
    while (!stk.empty()) { std::cout << stk.top() << " "; stk.pop(); }
    std::cout << "\n";

    // --- std::queue (FIFO adapter) ---
    std::queue<int> q;
    for (int i = 1; i <= 5; ++i) q.push(i);
    std::cout << "queue (FIFO): ";
    while (!q.empty()) { std::cout << q.front() << " "; q.pop(); }
    std::cout << "\n";

    // --- std::priority_queue (max-heap by default) ---
    std::priority_queue<int> pq{};
    for (int x : {3, 1, 4, 1, 5, 9, 2, 6}) pq.push(x);
    std::cout << "priority_queue (max): ";
    while (!pq.empty()) { std::cout << pq.top() << " "; pq.pop(); }
    std::cout << "\n";

    // Min-heap: reverse comparator
    std::priority_queue<int, std::vector<int>, std::greater<int>> min_pq;
    for (int x : {3, 1, 4, 1, 5, 9}) min_pq.push(x);
    std::cout << "priority_queue (min): ";
    while (!min_pq.empty()) { std::cout << min_pq.top() << " "; min_pq.pop(); }
    std::cout << "\n";

    return 0;
}
