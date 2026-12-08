#pragma once
#include "GameModel.h"
#include "GameView.h"

class GameController
{
public:
    void Init();
    void Update();
    void Draw();

private:
    GameModel gamemodel;
    GameView gameview;
};