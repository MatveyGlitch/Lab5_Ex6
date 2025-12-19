#include "Player.h"

void Player::reset()
{
    hand1 = Hand();
    hand2.reset();
    splitted = false;
}
