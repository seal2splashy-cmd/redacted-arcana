#include "Hand.h"
#include <stdexcept>
#include <algorithm>

void Hand::addCard(PlayingCard card) {
    if (isFull()) throw std::runtime_error("Hand is full");
    cards_.push_back(card);
    selected_.push_back(false);
}

void Hand::removeCard(int index) {
    cards_.erase(cards_.begin() + index);
    selected_.erase(selected_.begin() + index);
}

void Hand::clear() {
    cards_.clear();
    selected_.clear();
}

void Hand::toggleSelect(int index) {
    selected_[index] = !selected_[index];
}

void Hand::clearSelection() {
    std::fill(selected_.begin(), selected_.end(), false);
}

bool Hand::isSelected(int index) const {
    return selected_[index];
}

std::vector<PlayingCard> Hand::selectedCards() const {
    std::vector<PlayingCard> result;
    for (int i = 0; i < static_cast<int>(cards_.size()); ++i) {
        if (selected_[i]) result.push_back(cards_[i]);
    }
    return result;
}
