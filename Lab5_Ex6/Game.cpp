#include "Game.h"
#include <iostream>
#include <sstream>
#include <ctime>
#include <functional>

Game::Game()
{
    rng.seed(static_cast<unsigned>(time(nullptr)));
    std::uniform_int_distribution<int> dist(0, 1);

    for (int i = 0; i < 4; ++i)
    {
        int type = dist(rng) ? 52 : 36;
        decks.emplace_back(type);
        decks.back().shuffle(rng);
    }
}

std::string Game::deckInfo() const
{
    std::ostringstream ss;
    for (const auto& d : decks)
        ss << "[" << d.remaining() << "] ";
    return ss.str();
}

Card Game::drawCard()
{
    std::vector<int> alive;
    for (size_t i = 0; i < decks.size(); ++i)
        if (!decks[i].empty())
            alive.push_back(static_cast<int>(i));

    std::uniform_int_distribution<int> dist(0, static_cast<int>(alive.size() - 1));
    return decks[alive[dist(rng)]].draw();
}

void Game::playHand(Hand& h, const std::string& name, bool allowSplit)
{
    while (true)
    {
        std::cout << "Decks: " << deckInfo() << "\n";
        std::cout << "Dealer: " << dealer.showHidden() << "\n";
        std::cout << name << ": " << h << " (" << h.score() << ")\n";

        std::cout << "1. Stand\n2. Hit\n";
        if (allowSplit && !player.splitted &&
            h.getCards().size() == 2 &&
            h.getCards()[0].getRank() == h.getCards()[1].getRank())
            std::cout << "3. Split\n";

        int choice;
        std::cin >> choice;

        if (choice == 1) return;

        if (choice == 2)
        {
            try {
                Card card = drawCard();
                h.add(card);
                std::cout << name << " got: " << card << "\n";
                h.check();
            }
            catch (...) {
                std::cout << name << ": BUST!\n";
                return;
            }
        }

        if (choice == 3 && allowSplit && !player.splitted)
        {
            if (player.money < player.bet) {
                std::cout << "Not enough money!\n";
                continue;
            }

            player.splitted = true;
            player.money -= player.bet;

            player.hand2 = std::make_unique<Hand>();
            player.hand2->add(h.getCards()[1]);

            Card first = h.getCards()[0];
            h = Hand();
            h.add(first);
            h.add(drawCard());

            player.hand2->add(drawCard());

            std::cout << "=== Split executed ===\n";
            return;
        }
    }
}

int Game::settle(const Hand& h)
{
    if (h.isBust()) return -player.bet;

    int ps = h.score();
    int ds = dealer.hand.score();

    if (h.isBlackjack() && !dealer.hand.isBlackjack())
        return static_cast<int>(1.5 * player.bet);

    if (dealer.hand.isBust()) return player.bet;
    if (ps > ds) return player.bet;
    if (ps < ds) return -player.bet;

    return 0;
}

void Game::round()
{
    std::cout << "Decks: " << deckInfo() << "\n";
    std::cout << "Your bet? ";
    std::cin >> player.bet;
    player.money -= player.bet;

    player.reset();
    dealer.hand = Hand();

    player.hand1.add(drawCard());
    dealer.hand.add(drawCard());
    player.hand1.add(drawCard());
    dealer.hand.add(drawCard());

    std::cout << "You: " << player.hand1 << "\n";
    std::cout << "Dealer: " << dealer.showHidden() << "\n";

    playHand(player.hand1, "Hand 1", true);

    if (player.splitted)
        playHand(*player.hand2, "Hand 2", false);

    if (!player.hand1.isBust() ||
        (player.hand2 && !player.hand2->isBust()))
        dealer.play([&]() { return drawCard(); });

    std::cout << "Dealer: " << dealer.hand << " (" << dealer.hand.score() << ")\n";

    int sum = settle(player.hand1);
    if (player.hand2) sum += settle(*player.hand2);

    player.money += (player.hand2 ? 2 : 1) * player.bet + sum;

    std::cout << "Round: " << (sum >= 0 ? "+" : "") << sum << "\n";
    std::cout << "Balance: " << player.money << "\n";
}

void Game::start()
{
    std::cout << "=== Console BlackJack ===\n";

    while (player.money > 0)
    {
        std::cout << "\nBalance: " << player.money << "\n";
        round();

        std::cout << "Play again? (1/0): ";
        int x; std::cin >> x;
        if (!x) break;
    }
}
