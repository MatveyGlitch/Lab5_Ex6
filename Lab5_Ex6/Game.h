#pragma once
#include <vector>
#include <random>
#include "Deck.h"
#include "Dealer.h"
#include "Player.h"

class Game
{
private:
    std::mt19937 rng;
    std::vector<Deck> decks;
    Player player;
    Dealer dealer;

public:
    Game();
    void start();

private:
    std::string deckInfo() const;
    Card drawCard();
    void playHand(Hand& h, const std::string& name, bool allowSplit);
    int settle(const Hand& h);
    void round();
};
