#include <iostream>
#include <string>
#include <cctype>
#include <unordered_set>

#include "stats_mode.h"

namespace stats_mode {

static std::string to_lower_copy(const std::string& s) {
    std::string out = s;
    for (std::size_t i = 0; i < out.size(); i++) {
        unsigned char uc = static_cast<unsigned char>(out[i]);
        out[i] = static_cast<char>(std::tolower(uc));
    }
    return out;
}

void run(int argc, char* argv[]) {
    // Require one additional argument
    if (argc < 3) {
        return;
    }

    std::string s = argv[2];

    // Total length
    std::cout << s.size() << "\n";

    // Count unique characters
    std::unordered_set<char> uniq;
    for (char ch : s) {
        uniq.insert(ch);
    }
    std::cout << uniq.size() << "\n";

    // Alphanumeric only
    bool alnum_only = true;
    for (char ch : s) { // range-based for required
        unsigned char uc = static_cast<unsigned char>(ch);
        if (!std::isalnum(uc)) {
            alnum_only = false;
            break;
        }
    }
    std::cout << (alnum_only ? "true\n" : "false\n");

    // Reverse string (index-based access + size_t)
    std::string rev;
    rev.reserve(s.size());
    for (std::size_t i = s.size(); i > 0; i--) {
        rev.push_back(s[i - 1]);
    }
    std::cout << rev << "\n";

    // Remove spaces
    std::string nospace;
    for (char ch : s) {
        unsigned char uc = static_cast<unsigned char>(ch);
        if (!std::isspace(uc)) nospace.push_back(ch);
    }
    std::cout << nospace << "\n";

    // Palindrome check (case-insensitive) on the no-space version
    std::string t = to_lower_copy(nospace);
    bool pal = true;
    if (!t.empty()) {
        std::size_t i = 0;
        std::size_t j = t.size() - 1;
        while (i < j) {
            if (t[i] != t[j]) {
                pal = false;
                break;
            }
            i++;
            j--;
        }
    }
    std::cout << (pal ? "true\n" : "false\n");
}

} // namespace stats_mode