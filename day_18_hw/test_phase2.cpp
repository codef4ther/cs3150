#include <iostream>
#include "linked_list_unique.hpp"

int main() {
    std::cout << "=== Phase 2: unique_ptr ===\n";
    LinkedList list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.print(std::cout);
    std::cout << "(unique_ptr chain auto-destructs on scope exit)\n";
    return 0;
}
