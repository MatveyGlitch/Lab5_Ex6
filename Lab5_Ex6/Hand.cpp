#include "Hand.h"
#include <numeric>
#include <algorithm>

void Hand::add(const Card& c)
{
    cards.push_back(c);
}

const std::vector<Card>& Hand::getCards() const
{
    return cards;
}

int Hand::score() const
{
    int sum = std::accumulate(cards.begin(), cards.end(), 0,
        [](int acc, const Card& c) {
            return acc + c.getValue();
        });

    int aces = std::count_if(cards.begin(), cards.end(),
        [](const Card& c) {
            return c.getRank() == 14;
        });

    while (sum > 21 && aces-- > 0)
        sum -= 10;

    return sum;
}

bool Hand::isBlackjack() const
{
    return cards.size() == 2 && score() == 21;
}

bool Hand::isBust() const
{
    return score() > 21;
}

void Hand::check() const
{
    if (isBust())
        throw BustException{};
}

std::ostream& operator<<(std::ostream& os, const Hand& h)
{
    std::for_each(h.cards.begin(), h.cards.end(),
        [&os](const Card& c) {
            os << c << " ";
        });
    return os;
}
