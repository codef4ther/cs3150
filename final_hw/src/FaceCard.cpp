#include "FaceCard.h"

FaceCard::FaceCard(const std::string& suit, int rank)
    : suit_(suit), rank_(rank) {}

int FaceCard::value() const { return rank_; }

std::string FaceCard::toString() const {
    std::string name;
    if (rank_ == 11) name = "Jack";
    else if (rank_ == 12) name = "Queen";
    else name = "King";
    return name + " of " + suit_;
}
