#pragma once
#include "Hand.h"
#include <memory>

class Player
{
public:
    Hand hand1;
    std::unique_ptr<Hand> hand2;

    int money = 100000;
    int bet = 0;
    bool splitted = false;

    void reset();
};
