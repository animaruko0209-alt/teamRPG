#include "FloorControl.h"

void FloorControl::ShowCurrentFloor(std::ostream& output) const
{
    view_.ShowCurrentFloor(output, model_.CurrentFloor(), FloorModel::LastFloor);
}

FloorModel::Phase FloorControl::CurrentPhase() const
{
    return model_.CurrentPhase();
}

bool FloorControl::RecordBattleResult(bool won, std::ostream& output)
{
    const bool recorded = model_.RecordBattleResult(won);
    if (recorded && CurrentPhase() == FloorModel::Phase::Cleared)
    {
        view_.ShowClear(output, FloorModel::LastFloor);
    }
    return recorded;
}

bool FloorControl::LeaveShop(std::ostream& output)
{
    const bool advanced = model_.LeaveShop();
    if (advanced)
    {
        ShowCurrentFloor(output);
    }
    return advanced;
}
