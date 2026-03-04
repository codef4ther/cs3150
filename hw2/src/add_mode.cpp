#include <iostream>
#include <string>

#include "add_mode.h"

namespace add_mode {

int add(int a, int b) {
    return a + b;
}

double add(double a, double b) {
    return a + b;
}

std::string add(std::string a, std::string b) {
    return a + b;
}

static bool all_digits(const std::string& x) {
    if (x.empty()) return false;
    for (char ch : x) {
        unsigned char uc = static_cast<unsigned char>(ch);
        if (!std::isdigit(uc)) return false;
    }
    return true;
}

void run(int argc, char* argv[]) {
    // Require two additional arguments
    if (argc < 4) {
        return;
    }

    std::string a = argv[2];
    std::string b = argv[3];

    // If both contain only digits -> int
    if (all_digits(a) && all_digits(b)) {
        int ai = std::stoi(a);
        int bi = std::stoi(b);
        int r = add(ai, bi);
        std::cout << "Result: " << std::to_string(r) << "\n";
        return;
    }

    // If either contains a decimal point -> double
    if (a.find('.') != std::string::npos || b.find('.') != std::string::npos) {
        double ad = std::stod(a);
        double bd = std::stod(b);
        double r = add(ad, bd);
        std::cout << "Result: " << std::to_string(r) << "\n";
        return;
    }

    // Otherwise -> string concat
    std::string r = add(a, b);
    std::cout << "Result: " << r << "\n";
}

} // namespace add_mode