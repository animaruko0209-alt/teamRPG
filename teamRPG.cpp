#include "Game.h"

#include <exception>
#include <iostream>
#include"SidePanel.h"

int main()
{
    try
    {
        EnableSidePanel();
        Game game;
        game.Init();
        game.Update();
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}