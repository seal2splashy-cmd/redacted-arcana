#pragma once
#include "PlayingCard.h"
#include <vector>
#include <algorithm>
#include <random>
#include <stdexcept>

template<typename T>
class Deck {
public:
    void add(T card)       { cards_.push_back(std::move(card)); }
    void shuffle()         { std::shuffle(cards_.begin(), cards_.end(), rng_); }
    bool isEmpty() const   { return cards_.empty(); }
    size_t size() const    { return cards_.size(); }

    T draw() {
        if (isEmpty()) throw std::runtime_error("Deck is empty");
        T card = std::move(cards_.back());
        cards_.pop_back();
        return card;
    }

    const std::vector<T>& cards() const { return cards_; }

private:
    std::vector<T> cards_;
    std::mt19937 rng_{ std::random_device{}() };
};

// Factory — builds and shuffles a standard 52-card deck
inline Deck<PlayingCard> makeFull52() {
    Deck<PlayingCard> deck;
    for (auto suit : { Suit::Clubs, Suit::Diamonds, Suit::Hearts, Suit::Spades }) {
        for (int r = 2; r <= 14; ++r) {
            deck.add({ suit, static_cast<Rank>(r) });
        }
    }
    deck.shuffle();
    return deck;
}
