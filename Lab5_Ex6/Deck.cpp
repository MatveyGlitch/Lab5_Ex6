#include "Deck.h"
#include <algorithm>
#include <stdexcept>

Deck::Deck(int type) : pos(0)
{
    int start = (type == 52 ? 2 : 6);
    for (int r = start; r <= 14; ++r)
        for (int s = 0; s < 4; ++s)
            cards.emplace_back(r, static_cast<Suit>(s));
}

void Deck::shuffle(std::mt19937& rng)
{
    std::shuffle(cards.begin(), cards.end(), rng);
    pos = 0;
}

bool Deck::empty() const
{
    return pos >= cards.size();
}

int Deck::remaining() const
{
    return static_cast<int>(cards.size() - pos);
}

Card Deck::draw()
{
    if (empty())
        throw std::runtime_error("Deck empty");
    return cards[pos++];
}
