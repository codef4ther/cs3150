#include <iostream>
#include "while_count_utils.h"

namespace while_count_utils {

void runWhileCount() {
    std::cout << "Enter a number to count to:\n";
    int n;
    std::cin >> n;

    while (n > 10) {
        std::cout << "I'm programmed to only count up to 10!\n";
        std::cout << "Enter a number to count to:\n";
        std::cin >> n;
    }

    int i = 1;
    while (i <= n) {
        if (i == 5) {
            i++;
            continue;
        }
        std::cout << i << "\n";
        i++;
    }
}

}