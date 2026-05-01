#include <iostream>
#include "doubly_linked_list_weak.hpp"

int main() {
    std::cout << "=== Phase 4: weak_ptr (cycle fixed) ===\n";
    {
        DoublyLinkedList list;
        list.push_back(1);
        list.push_back(2);
        list.push_back(3);
        list.print_forward(std::cout);
        list.print_backward(std::cout);
    }
    // All node destructors WILL fire here — no cycle
    std::cout << "Finished scope\n";
    return 0;
}
