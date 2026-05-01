#include <iostream>
#include <string>
#include <string_view>
#include <vector>

// string_view is a non-owning reference to a string — no allocation, no copy.
// Use for read-only parameters to accept string literals, std::string,
// and substrings without conversion.

std::string_view first_word(std::string_view text) {
    auto pos = text.find(' ');
    return text.substr(0, pos);  // returns a view into the original — no copy
}

bool starts_with_vowel(std::string_view s) {
    if (s.empty()) return false;
    return std::string_view{"aeiouAEIOU"}.find(s[0]) != std::string_view::npos;
}

void process(std::string_view sv) {
    // Trim leading/trailing spaces without allocation
    while (!sv.empty() && sv.front() == ' ') sv.remove_prefix(1);
    while (!sv.empty() && sv.back()  == ' ') sv.remove_suffix(1);
    std::cout << "[" << sv << "]\n";
}

int main() {
    // Accepts string literals — no heap allocation
    std::string_view sv1{"hello"};

    // Accepts std::string — no copy
    std::string str{"world"};
    std::string_view sv2{str};

    // Substring — still no allocation (just moves start/length)
    std::string_view sv3 = sv2.substr(1, 3);
    std::cout << sv3 << "\n";  // "orl"

    // All std::string query operations available
    std::string_view text{"The quick brown fox"};
    std::cout << "first word: " << first_word(text) << "\n";
    std::cout << "length: " << text.length() << "\n";
    std::cout << "find 'quick': " << text.find("quick") << "\n";

    // Parsing without allocation — view into pieces of the original
    process("  hello world  ");
    process("  padded  ");

    // Convert back to string when you need ownership
    std::string owned{first_word(text)};
    owned += "!";
    std::cout << owned << "\n";

    // DANGER: never store a string_view to a temporary string
    // std::string_view dangling = std::string{"temp"};  // UB!

    // Comparison works across string/string_view/literal
    std::cout << (sv1 == "hello") << "\n";         // true
    std::cout << (sv2 == str) << "\n";             // true
    std::cout << starts_with_vowel("apple") << "\n"; // true
    std::cout << starts_with_vowel("banana") << "\n"; // false

    return 0;
}
