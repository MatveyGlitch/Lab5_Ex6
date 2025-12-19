#include <Windows.h>
#include <iostream>
#include "Game.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Game game;
    game.start();
    return 0;
}
