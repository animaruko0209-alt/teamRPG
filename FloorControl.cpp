#include "FloorControl.h"

void FloorControl::ShowCurrentFloor(std::ostream& output) const
{
    view_.ShowCurrentFloor(output, model_.CurrentFloor(), FloorModel::LastFloor);
}

FloorModel::Phase FloorControl::CurrentPhase() const
{
    return model_.CurrentPhase();
}

bool FloorControl::RecordBattleResult(bool won)
{
    return model_.RecordBattleResult(won);
}

bool FloorControl::LeaveShop()
{
    return model_.LeaveShop();
}
