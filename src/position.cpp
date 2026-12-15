#include "position.h"

#include <algorithm>
#include <cstdlib>

Position::Position(int row, int column) : row_(row), column_(column) {}

int Position::GetRow() const {
    return row_;
}

int Position::GetColumn() const {
    return column_;
}

bool Position::IsEqualTo(Position other) const {
    return row_ == other.row_ && column_ == other.column_;
}

Position Position::Moved(Direction direction) const {
    int row_offset = 0;
    int column_offset = 0;
    switch (direction) {
        case Direction::kUp:
            row_offset = -1;
            break;
        case Direction::kDown:
            row_offset = 1;
            break;
        case Direction::kLeft:
            column_offset = -1;
            break;
        case Direction::kRight:
            column_offset = 1;
            break;
    }
    return Position(row_ + row_offset, column_ + column_offset);
}

int Position::DistanceTo(Position other) const {
    return std::abs(row_ - other.row_) + std::abs(column_ - other.column_);
}

int Position::ChebyshevDistanceTo(Position other) const {
    return std::max(std::abs(row_ - other.row_), std::abs(column_ - other.column_));
}