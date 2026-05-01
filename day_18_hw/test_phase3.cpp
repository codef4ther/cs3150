#include <iostream>
#include "doubly_linked_list_shared.hpp"

int main() {
    std::cout << "=== Phase 3: shared_ptr (cycle demo) ===\n";
    {
        DoublyLinkedList list;
        list.push_back(1);
        list.push_back(2);
        list.push_back(3);
        list.print_forward(std::cout);
    }
    // Node destructors will NOT all fire here due to reference cycle
    std::cout << "Finished scope\n";
    return 0;
}
