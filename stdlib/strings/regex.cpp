#include <iostream>
#include <regex>
#include <string>
#include <vector>

int main() {
    // regex_match — entire string must match
    std::regex email_re{R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})"};
    std::cout << std::boolalpha;
    std::cout << "valid email: " << std::regex_match("user@example.com", email_re) << "\n";
    std::cout << "invalid:     " << std::regex_match("not-an-email", email_re) << "\n";

    // regex_search — find a match anywhere in the string
    std::string text = "Call 555-1234 or 800-555-0100 for help.";
    std::regex phone_re{R"(\d{3}-\d{4})"};
    std::smatch m;

    if (std::regex_search(text, m, phone_re))
        std::cout << "first phone: " << m[0] << "\n";

    // Find all matches with sregex_iterator
    std::cout << "all phones: ";
    for (auto it = std::sregex_iterator(text.begin(), text.end(), phone_re);
         it != std::sregex_iterator{}; ++it)
        std::cout << (*it)[0] << " ";
    std::cout << "\n";

    // Capture groups
    std::regex date_re{R"((\d{4})-(\d{2})-(\d{2}))"};
    std::string s = "Event on 2024-03-15 and 2024-07-04";
    for (auto it = std::sregex_iterator(s.begin(), s.end(), date_re);
         it != std::sregex_iterator{}; ++it) {
        auto& match = *it;
        std::cout << "year=" << match[1] << " month=" << match[2]
                  << " day=" << match[3] << "\n";
    }

    // regex_replace
    std::string masked = std::regex_replace(text, phone_re, "XXX-XXXX");
    std::cout << masked << "\n";

    // Named character classes and anchors
    std::regex word_re{R"(\b\w{5}\b)"};  // exactly 5-letter words
    std::string sentence = "Hello world and every person alive";
    std::cout << "5-letter words: ";
    for (auto it = std::sregex_iterator(sentence.begin(), sentence.end(), word_re);
         it != std::sregex_iterator{}; ++it)
        std::cout << (*it)[0] << " ";
    std::cout << "\n";

    return 0;
}
