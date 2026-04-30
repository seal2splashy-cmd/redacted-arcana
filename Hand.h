#pragma once
#include "PlayingCard.h"
#include <vector>

class Hand {
public:
    static constexpr int MAX_CARDS = 8;

    void addCard(PlayingCard card);
    void removeCard(int index);
    void clear();

    void toggleSelect(int index);
    void clearSelection();

    const std::vector<PlayingCard>& cards() const { return cards_; }
    bool isSelected(int index) const;
    std::vector<PlayingCard> selectedCards() const;
    int size() const { return static_cast<int>(cards_.size()); }
    bool isFull() const { return size() >= MAX_CARDS; }

private:
    std::vector<PlayingCard> cards_;
    std::vector<bool> selected_;
};
