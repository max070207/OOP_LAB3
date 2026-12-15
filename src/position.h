#pragma once

#include "direction.h"

class Position {
public:
    Position(int row, int column);

    int GetRow() const;
    int GetColumn() const;
    bool IsEqualTo(Position other) const;
    Position Moved(Direction direction) const;
    int DistanceTo(Position other) const;
    int ChebyshevDistanceTo(Position other) const;

private:
    int row_;
    int column_;
};