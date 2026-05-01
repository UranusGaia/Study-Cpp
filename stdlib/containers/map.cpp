#include <iostream>
#include <map>
#include <string>
#include <unordered_map>

int main() {
    // --- std::map (red-black tree, sorted keys, O(log n)) ---
    std::map<std::string, int> word_count;

    std::string words[]{"the", "quick", "brown", "fox", "the", "quick", "the"};
    for (const auto& w : words) ++word_count[w];  // operator[] inserts with 0 default

    // Iterate in sorted key order
    for (const auto& [word, count] : word_count)
        std::cout << word << ": " << count << "\n";

    // find vs operator[] — find doesn't insert
    if (auto it = word_count.find("fox"); it != word_count.end())
        std::cout << "found fox: " << it->second << "\n";

    // insert_or_assign (C++17) — returns {iterator, bool}
    auto [it, inserted] = word_count.insert_or_assign("fox", 99);
    std::cout << "fox now: " << it->second << " (inserted=" << inserted << ")\n";

    // try_emplace (C++17) — only inserts if key absent, avoids constructing value if key exists
    word_count.try_emplace("new_word", 1);
    word_count.try_emplace("the", 100);  // key exists — no-op
    std::cout << "the: " << word_count["the"] << "\n";  // unchanged

    // --- std::multimap — multiple values per key ---
    std::multimap<int, std::string> scores;
    scores.emplace(90, "alice");
    scores.emplace(85, "bob");
    scores.emplace(90, "carol");

    auto [lo, hi] = scores.equal_range(90);
    std::cout << "score 90: ";
    for (auto it2 = lo; it2 != hi; ++it2) std::cout << it2->second << " ";
    std::cout << "\n";

    // --- std::unordered_map (hash table, O(1) avg) ---
    std::unordered_map<std::string, int> umap;
    umap.reserve(16);  // pre-allocate buckets to reduce rehashing
    umap["one"] = 1;
    umap["two"] = 2;
    umap["three"] = 3;

    std::cout << "bucket_count=" << umap.bucket_count()
              << " load_factor=" << umap.load_factor() << "\n";

    // contains (C++20)
    std::cout << "has 'two': " << (umap.count("two") > 0) << "\n";  // contains() is C++20

    return 0;
}
