#pragma once
#include "Card.h"
#include <deque>
#include <memory>
#include <ostream>
#include <utility>

class Deck {
    std::deque<std::unique_ptr<Card>> cards_;
public:
    Deck() = default;
    Deck(const Deck&) = delete;
    Deck& operator=(const Deck&) = delete;
    Deck(Deck&&) = default;
    Deck& operator=(Deck&&) = default;

    void addToBottom(std::unique_ptr<Card> card);
    std::unique_ptr<Card> draw();
    bool empty() const;
    size_t size() const;

    std::pair<Deck, Deck> split();

    auto begin() { return cards_.begin(); }
    auto end()   { return cards_.end(); }
    auto begin() const { return cards_.cbegin(); }
    auto end()   const { return cards_.cend(); }

    friend std::ostream& operator<<(std::ostream& os, const Deck& d);
};