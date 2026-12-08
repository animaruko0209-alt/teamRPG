#include "FloorView.h"

#include <ostream>

void FloorView::ShowCurrentFloor(std::ostream& output, int currentFloor, int lastFloor) const
{
    output << "Floor " << currentFloor << " / " << lastFloor << '\n';
}
