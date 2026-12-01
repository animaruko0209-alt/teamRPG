#pragma once

#include <iosfwd>

class FloorView
{
public:
    void ShowCurrentFloor(std::ostream& output, int currentFloor, int lastFloor) const;
};

