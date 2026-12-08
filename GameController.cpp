#include "GameController.h"

#include <iostream>

void GameController::Init()
{
}

void GameController::Update()
{
}

void GameController::Draw()
{
    gameview.Draw(gamemodel, std::cout);
    floorcontroller.ShowCurrentFloor(std::cout);
}