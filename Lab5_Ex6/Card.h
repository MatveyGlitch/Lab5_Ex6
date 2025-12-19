#pragma once
#include <string>
#include <iostream>

enum class Suit { Spades, Hearts, Diamonds, Clubs };

class Card
{
private:
    int rank;
    Suit suit;

public:
    Card(int r, Suit s);

    int getValue() const;
    int getRank() const;
    Suit getSuit() const;

    std::string getRankStr() const;
    std::string getSuitStr() const;

    friend std::ostream& operator<<(std::ostream& os, const Card& c);
};
