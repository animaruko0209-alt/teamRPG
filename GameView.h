#pragma once

#include <iosfwd>
#include <string> 

#include "GameModel.h"


class GameView
{
public:
    void Draw(const GameModel& model, std::ostream& output) const;
    void DrawShop(const GameModel& model, std::ostream& output,
        int nextFloor,
        const std::string& notice = "") const;
    void DrawFormation(const GameModel& model, int next_floor, std::ostream& output) const;
};