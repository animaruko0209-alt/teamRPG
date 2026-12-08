#pragma once

#include "FloorModel.h"
#include "FloorView.h"

#include <iostream>

class FloorControl
{
public:
    void ShowCurrentFloor(std::ostream& output) const;
    FloorModel::Phase CurrentPhase() const;
    bool RecordBattleResult(bool won, std::ostream& output = std::cout);
    bool LeaveShop(std::ostream& output = std::cout);

private:
    FloorModel model_;
    FloorView view_;
};

