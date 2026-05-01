#include "PlayingCard.h"

PlayingCard::PlayingCard(const std::string& suit, int rank)
    : suit_(suit), rank_(rank) {}

int PlayingCard::value() const { return rank_; }

std::string PlayingCard::toString() const {
    std::string name;
    if (rank_ == 1) name = "Ace";
    else name = std::to_string(rank_);
    return name + " of " + suit_;
}
