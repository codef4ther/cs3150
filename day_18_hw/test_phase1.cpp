#include <iostream>
#include "linked_list_raw.hpp"

int main() {
    std::cout << "=== Phase 1: Raw Pointers ===\n";
    LinkedList list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.print(std::cout);
    std::cout << "(list goes out of scope, destructor frees memory)\n";
    return 0;
}
