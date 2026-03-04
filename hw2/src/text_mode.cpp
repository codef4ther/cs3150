#include <iostream>
#include <string>
#include <cctype>

#include "text_mode.h"

namespace text_mode {

void run(int argc, char* argv[]) {
    // Require a third argument
    if (argc < 3) {
        return;
    }

    // Convert to std::string
    std::string s = argv[2];

    // Print original string
    std::cout << s << "\n";

    // Print length using size() and size_t
    std::size_t len = s.size();
    std::cout << len << "\n";

    // Count types using ONE range-based for loop
    std::size_t letters = 0, digits = 0, spaces = 0, punct = 0;
    for (char ch : s) {
        unsigned char uc = static_cast<unsigned char>(ch);
        if (std::isalpha(uc)) letters++;
        if (std::isdigit(uc)) digits++;
        if (std::isspace(uc)) spaces++;
        if (std::ispunct(uc)) punct++;
    }

    std::cout << letters << "\n";
    std::cout << digits << "\n";
    std::cout << spaces << "\n";
    std::cout << punct << "\n";

    // Build and print uppercase COPY (index-based loop + size_t)
    std::string upper = s;
    for (std::size_t i = 0; i < upper.size(); i++) {
        unsigned char uc = static_cast<unsigned char>(upper[i]);
        upper[i] = static_cast<char>(std::toupper(uc));
    }
    std::cout << upper << "\n";

    // Modify original string in place to lowercase and print
    for (std::size_t i = 0; i < s.size(); i++) {
        unsigned char uc = static_cast<unsigned char>(s[i]);
        s[i] = static_cast<char>(std::tolower(uc));
    }
    std::cout << s << "\n";

    // Use find() to check if contains "test"
    if (s.find("test") != std::string::npos) {
        std::cout << "true\n";
    } else {
        std::cout << "false\n";
    }

    // If a space exists, extract first word using substr()
    std::size_t pos = s.find(' ');
    if (pos != std::string::npos) {
        std::string first = s.substr(0, pos);
        std::cout << first << "\n";
    }
}

} // namespace text_mode