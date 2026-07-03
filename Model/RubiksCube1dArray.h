#ifndef RUBIKS_CUBE_SOLVER_MODEL_RUBIKS_CUBE_1D_ARRAY_H
#define RUBIKS_CUBE_SOLVER_MODEL_RUBIKS_CUBE_1D_ARRAY_H

#include "Model/RubiksCube.h"

class RubiksCube1dArray : public RubiksCube {
public:
    RubiksCube1dArray();

    Color getColor(Face face, int row, int col) const override;
    StateArray getState() const override;
    void setState(const StateArray& state) override;

private:
    StateArray cells;
};

#endif
