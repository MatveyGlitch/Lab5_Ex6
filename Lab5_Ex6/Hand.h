#pragma once
#include <vector>
#include <iostream>
#include "Card.h"

class BustException {};

class Hand
{
private:
    std::vector<Card> cards;

public:
    void add(const Card& c);
    int score() const;

    bool isBlackjack() const;
    bool isBust() const;

    const std::vector<Card>& getCards() const;
    void check() const;

    friend std::ostream& operator<<(std::ostream& os, const Hand& h);
};

