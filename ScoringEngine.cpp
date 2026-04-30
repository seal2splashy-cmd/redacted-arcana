#include "ScoringEngine.h"
#include <algorithm>
#include <map>

HandResult ScoringEngine::evaluate(const std::vector<PlayingCard>& cards) const {
    HandType type = classify(cards);

    int cardChips = 0;
    for (const auto& c : cards) cardChips += c.chipValue();

    int chips = baseChips(type) + cardChips;
    float mult = baseMult(type);

    return { type, chips, mult, static_cast<int>(chips * mult), handName(type) };
}

HandType ScoringEngine::classify(const std::vector<PlayingCard>& cards) const {
    if (cards.empty()) return HandType::HighCard;

    // Count rank frequencies
    std::map<int, int> freq;
    for (const auto& c : cards)
        freq[static_cast<int>(c.rank)]++;

    std::vector<int> counts;
    for (auto& [rank, count] : freq) counts.push_back(count);
    std::sort(counts.rbegin(), counts.rend());

    bool flush    = isFlush(cards);
    bool straight = isStraight(cards);

    if (flush && straight) {
        // Royal flush: A K Q J 10 all same suit
        bool hasAce = false, hasTen = false;
        for (const auto& c : cards) {
            if (c.rank == Rank::Ace)  hasAce = true;
            if (c.rank == Rank::Ten)  hasTen = true;
        }
        return (hasAce && hasTen) ? HandType::RoyalFlush : HandType::StraightFlush;
    }
    if (counts[0] == 4) return HandType::FourOfAKind;
    if (counts[0] == 3 && counts.size() >= 2 && counts[1] == 2) return HandType::FullHouse;
    if (flush)          return HandType::Flush;
    if (straight)       return HandType::Straight;
    if (counts[0] == 3) return HandType::ThreeOfAKind;
    if (counts[0] == 2 && counts.size() >= 2 && counts[1] == 2) return HandType::TwoPair;
    if (counts[0] == 2) return HandType::Pair;
    return HandType::HighCard;
}

bool ScoringEngine::isFlush(const std::vector<PlayingCard>& cards) const {
    if (cards.size() < 5) return false;
    Suit s = cards[0].suit;
    for (const auto& c : cards)
        if (c.suit != s) return false;
    return true;
}

bool ScoringEngine::isStraight(const std::vector<PlayingCard>& cards) const {
    if (cards.size() < 5) return false;

    std::vector<int> ranks;
    for (const auto& c : cards) ranks.push_back(static_cast<int>(c.rank));
    std::sort(ranks.begin(), ranks.end());
    ranks.erase(std::unique(ranks.begin(), ranks.end()), ranks.end());
    if (ranks.size() != 5) return false;

    // Normal straight
    if (ranks.back() - ranks.front() == 4) return true;

    // Ace-low straight: A 2 3 4 5 — ace is rank 14, treat as 1
    if (ranks.back() == 14) {
        std::vector<int> aceLow = { 1, ranks[0], ranks[1], ranks[2], ranks[3] };
        std::sort(aceLow.begin(), aceLow.end());
        if (aceLow.back() - aceLow.front() == 4) return true;
    }

    return false;
}

int ScoringEngine::baseChips(HandType type) const {
    switch (type) {
        case HandType::HighCard:      return 5;
        case HandType::Pair:          return 10;
        case HandType::TwoPair:       return 20;
        case HandType::ThreeOfAKind:  return 30;
        case HandType::Straight:      return 30;
        case HandType::Flush:         return 35;
        case HandType::FullHouse:     return 40;
        case HandType::FourOfAKind:   return 60;
        case HandType::StraightFlush: return 100;
        case HandType::RoyalFlush:    return 100;
    }
    return 5;
}

float ScoringEngine::baseMult(HandType type) const {
    switch (type) {
        case HandType::HighCard:      return 1.0f;
        case HandType::Pair:          return 2.0f;
        case HandType::TwoPair:       return 2.0f;
        case HandType::ThreeOfAKind:  return 3.0f;
        case HandType::Straight:      return 4.0f;
        case HandType::Flush:         return 4.0f;
        case HandType::FullHouse:     return 4.0f;
        case HandType::FourOfAKind:   return 7.0f;
        case HandType::StraightFlush: return 8.0f;
        case HandType::RoyalFlush:    return 8.0f;
    }
    return 1.0f;
}

std::string ScoringEngine::handName(HandType type) const {
    switch (type) {
        case HandType::HighCard:      return "HIGH CARD";
        case HandType::Pair:          return "PAIR";
        case HandType::TwoPair:       return "TWO PAIR";
        case HandType::ThreeOfAKind:  return "THREE OF A KIND";
        case HandType::Straight:      return "STRAIGHT";
        case HandType::Flush:         return "FLUSH";
        case HandType::FullHouse:     return "FULL HOUSE";
        case HandType::FourOfAKind:   return "FOUR OF A KIND";
        case HandType::StraightFlush: return "STRAIGHT FLUSH";
        case HandType::RoyalFlush:    return "ROYAL FLUSH";
    }
    return "UNKNOWN";
}
