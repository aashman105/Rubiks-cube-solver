#include "Model/RubiksCube1dArray.h"

RubiksCube1dArray::RubiksCube1dArray() : cells(RubiksCube::solvedState()) {}

RubiksCube::Color RubiksCube1dArray::getColor(Face face, int row, int col) const {
    return cells[static_cast<size_t>(static_cast<int>(face) * 9 + row * 3 + col)];
}

RubiksCube::StateArray RubiksCube1dArray::getState() const {
    return cells;
}

void RubiksCube1dArray::setState(const StateArray& state) {
    cells = state;
}
