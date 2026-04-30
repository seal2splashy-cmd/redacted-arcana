#pragma once
#include "PlayingCard.h"
#include <vector>
#include <string>

enum class HandType {
    HighCard, Pair, TwoPair, ThreeOfAKind,
    Straight, Flush, FullHouse, FourOfAKind,
    StraightFlush, RoyalFlush
};

struct HandResult {
    HandType type;
    int chips;   // base chips + sum of card chip values
    float mult;
    int score;   // chips * mult
    std::string name;
};

class ScoringEngine {
public:
    // Evaluates the best poker hand within the provided cards (1-5 cards).
    // Card chip values are added to base chips before multiplying.
    HandResult evaluate(const std::vector<PlayingCard>& cards) const;

private:
    HandType classify(const std::vector<PlayingCard>& cards) const;
    int      baseChips(HandType type) const;
    float    baseMult(HandType type) const;
    std::string handName(HandType type) const;

    bool isFlush(const std::vector<PlayingCard>& cards) const;
    bool isStraight(const std::vector<PlayingCard>& cards) const;
};
