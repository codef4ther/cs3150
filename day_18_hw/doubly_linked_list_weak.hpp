#pragma once
#include <iostream>
#include <memory>

class DoublyLinkedList {
private:
    struct Node {
        int value;
        std::shared_ptr<Node> next;
        std::weak_ptr<Node> prev;  // non-owning: breaks the cycle

        Node(int v) : value(v), next(nullptr), prev() {}

        ~Node() {
            std::cout << "Destroying node " << value << "\n";
        }
    };

    std::shared_ptr<Node> head_;
    std::shared_ptr<Node> tail_;

public:
    DoublyLinkedList() = default;
    ~DoublyLinkedList() = default;

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    void push_back(int value) {
        auto node = std::make_shared<Node>(value);
        if (tail_ == nullptr) {
            head_ = node;
            tail_ = node;
        } else {
            node->prev = tail_;       // weak_ptr: just observe, don't own
            tail_->next = node;
            tail_ = node;
        }
    }

    void print_forward(std::ostream& os) const {
        auto current = head_;
        while (current != nullptr) {
            os << current->value;
            if (current->next != nullptr) os << " -> ";
            current = current->next;
        }
        os << "\n";
    }

    void print_backward(std::ostream& os) const {
        // Start at tail, walk backward using prev (lock weak_ptr each step)
        auto current = tail_;
        while (current != nullptr) {
            os << current->value;
            auto previous = current->prev.lock();  // safe: returns empty if gone
            if (previous != nullptr) os << " -> ";
            current = previous;
        }
        os << "\n";
    }
};