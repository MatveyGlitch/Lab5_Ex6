#pragma once
#include <vector>
#include <random>
#include "Card.h"

class Deck
{
private:
    std::vector<Card> cards;
    size_t pos;

public:
    Deck(int type36or52);

    void shuffle(std::mt19937& rng);

    bool empty() const;
    int remaining() const;

    Card draw();
};
