#pragma once
#include "Hand.h"
#include <functional>

class Dealer
{
public:
    Hand hand;

    void play(std::function<Card()> draw);
    std::string showHidden() const;
};
