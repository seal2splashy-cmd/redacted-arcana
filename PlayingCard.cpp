#include "PlayingCard.h"

int PlayingCard::chipValue() const {
    int r = static_cast<int>(rank);
    if (r >= 10) return 10; // Jack, Queen, King
    if (rank == Rank::Ace) return 11;
    return r;
}

std::string PlayingCard::rankStr() const {
    switch (rank) {
        case Rank::Ace:   return "A";
        case Rank::King:  return "K";
        case Rank::Queen: return "Q";
        case Rank::Jack:  return "J";
        case Rank::Ten:   return "10";
        default:          return std::to_string(static_cast<int>(rank));
    }
}

std::string PlayingCard::suitStr() const {
    switch (suit) {
        case Suit::Clubs:    return "C";
        case Suit::Diamonds: return "D";
        case Suit::Hearts:   return "H";
        case Suit::Spades:   return "S";
    }
    return "";
}

Color PlayingCard::suitColor() const {
    return isRed() ? Color{220, 50, 50, 255} : Color{230, 230, 230, 255};
}

bool PlayingCard::isRed() const {
    return suit == Suit::Hearts || suit == Suit::Diamonds;
}
