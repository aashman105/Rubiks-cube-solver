#ifndef RUBIKS_CUBE_SOLVER_MODEL_RUBIKS_CUBE_3D_ARRAY_H
#define RUBIKS_CUBE_SOLVER_MODEL_RUBIKS_CUBE_3D_ARRAY_H

#include "Model/RubiksCube.h"

class RubiksCube3dArray : public RubiksCube {
public:
    RubiksCube3dArray();

    Color getColor(Face face, int row, int col) const override;
    StateArray getState() const override;
    void setState(const StateArray& state) override;

private:
    Color cube[6][3][3];
};

#endif
