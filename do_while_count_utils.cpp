#include <iostream>
#include "do_while_count_utils.h"

namespace do_while_count_utils {

void runDoWhileCount() {
    int x;

    do {
        std::cout << "Enter a number between 1 and 5:\n";
        std::cin >> x;
    } while (x < 1 || x > 5);

    int arr[] = {1, 2, 3, 4, 5};

    for (int v : arr) {
        std::cout << "Value: " << v << "\n";
        if (v == x) {
            break;
        }
    }
}

}