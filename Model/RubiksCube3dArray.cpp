#include "Model/RubiksCube3dArray.h"

RubiksCube3dArray::RubiksCube3dArray() {
    setState(RubiksCube::solvedState());
}

RubiksCube::Color RubiksCube3dArray::getColor(Face face, int row, int col) const {
    return cube[static_cast<int>(face)][row][col];
}

RubiksCube::StateArray RubiksCube3dArray::getState() const {
    StateArray state{};
    for (int face = 0; face < 6; ++face) {
        for (int row = 0; row < 3; ++row) {
            for (int col = 0; col < 3; ++col) {
                state[static_cast<size_t>(face * 9 + row * 3 + col)] = cube[face][row][col];
            }
        }
    }
    return state;
}

void RubiksCube3dArray::setState(const StateArray& state) {
    for (int face = 0; face < 6; ++face) {
        for (int row = 0; row < 3; ++row) {
            for (int col = 0; col < 3; ++col) {
                cube[face][row][col] = state[static_cast<size_t>(face * 9 + row * 3 + col)];
            }
        }
    }
}
