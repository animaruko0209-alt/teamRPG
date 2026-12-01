#pragma once

#include "FloorModel.h"
#include "FloorView.h"

class FloorControl
{
public:
    void ShowCurrentFloor(std::ostream& output) const;
    FloorModel::Phase CurrentPhase() const;
    bool RecordBattleResult(bool won);
    bool LeaveShop();

private:
    FloorModel model_;
    FloorView view_;
};

