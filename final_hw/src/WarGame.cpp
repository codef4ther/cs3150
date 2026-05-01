#include "WarGame.h"
#include <iostream>
#include <vector>
#include <memory>

static const int MAX_ROUNDS = 10000;

WarGame::WarGame(Deck deck, const std::string& outputPath)
    : round_(0), writer_(outputPath)
{
    // Alternating deal: A gets odd positions, B gets even positions
    bool toA = true;
    while (!deck.empty()) {
        auto card = deck.draw();
        if (toA) playerA_.addToBottom(std::move(card));
        else     playerB_.addToBottom(std::move(card));
        toA = !toA;
    }
}

void WarGame::play() {
    std::cout << "Starting War\n";

    while (!playerA_.empty() && !playerB_.empty() && round_ < MAX_ROUNDS) {
        std::cout << "Round " << round_ + 1 << "\n";
        playRound();
        writer_.writeRound(round_, playerA_, playerB_);
    }

    std::cout << "Game Over\n";

    if (playerA_.size() > playerB_.size()) {
        std::cout << "Player A wins with " << playerA_.size() << " cards!\n";
    } else if (playerB_.size() > playerA_.size()) {
        std::cout << "Player B wins with " << playerB_.size() << " cards!\n";
    } else {
        std::cout << "It's a tie!\n";
    }
}

void WarGame::playRound() {
    round_++;

    auto cardA = playerA_.draw();
    auto cardB = playerB_.draw();

    std::cout << "Player A plays " << cardA->toString() << "\n";
    std::cout << "Player B plays " << cardB->toString() << "\n";

    int valA = cardA->value();
    int valB = cardB->value();

    std::vector<std::unique_ptr<Card>> pile;
    pile.push_back(std::move(cardA));
    pile.push_back(std::move(cardB));

    if (valA > valB) {
        std::cout << "Player A wins round " << round_ << "\n";
        for (auto& c : pile) playerA_.addToBottom(std::move(c));
    } else if (valB > valA) {
        std::cout << "Player B wins round " << round_ << "\n";
        for (auto& c : pile) playerB_.addToBottom(std::move(c));
    } else {
        std::cout << "Tie!\n";
        playerA_.addToBottom(std::move(pile[0]));
        playerB_.addToBottom(std::move(pile[1]));
    }
}
