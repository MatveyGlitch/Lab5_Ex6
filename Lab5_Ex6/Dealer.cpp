#include "Dealer.h"
#include <sstream>

void Dealer::play(std::function<Card()> draw)
{
    while (hand.score() < 17)
        hand.add(draw());
}

std::string Dealer::showHidden() const
{
    if (hand.getCards().empty()) return "";
    std::ostringstream ss;
    ss << hand.getCards()[0] << " ??";
    return ss.str();
}
