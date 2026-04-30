#pragma once
#include <string>
#include <raylib.h>

enum class Suit { Clubs, Diamonds, Hearts, Spades };
enum class Rank { Two=2, Three, Four, Five, Six, Seven, Eight, Nine, Ten, Jack, Queen, King, Ace };

struct PlayingCard {
    Suit suit;
    Rank rank;

    int chipValue() const;
    std::string rankStr() const;
    std::string suitStr() const;
    Color suitColor() const;
    bool isRed() const;
};
