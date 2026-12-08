#pragma once
#include "GameModel.h"
#include "GameView.h"
#include "FloorControl.h"

class GameController
{
public:
    void Init();
    void Update();
    void Draw();

private:
    GameModel gamemodel;
    FloorControl floorControl;
    GameView gameview;
};