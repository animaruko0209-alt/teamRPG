#pragma once
#include "GameModel.h"
#include "GameView.h"
#include "FloorController.h"

class GameController
{
public:
    void Init();
    void Update();
    void Draw();

private:
    GameModel gamemodel;
    FloorController floorcontroller;
    GameView gameview;
};