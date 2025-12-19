#include "Card.h"

static const char* SUIT_UTF8[] =
{
    u8"\u2660",
    u8"\u2665",
    u8"\u2666",
    u8"\u2663"
};

Card::Card(int r, Suit s) : rank(r), suit(s) {}

int Card::getValue() const
{
    if (rank >= 11 && rank <= 13) return 10;
    if (rank == 14) return 11;
    return rank;
}

int Card::getRank() const { return rank; }
Suit Card::getSuit() const { return suit; }

std::string Card::getRankStr() const
{
    if (rank <= 10) return std::to_string(rank);
    return std::string(1, "JQKA"[rank - 11]);
}

std::string Card::getSuitStr() const
{
    return SUIT_UTF8[(int)suit];
}

std::ostream& operator<<(std::ostream& os, const Card& c)
{
    os << c.getRankStr() << c.getSuitStr();
    return os;
}
