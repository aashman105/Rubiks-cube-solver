#ifndef RUBIKS_CUBE_SOLVER_MODEL_RUBIKS_CUBE_BITBOARD_H
#define RUBIKS_CUBE_SOLVER_MODEL_RUBIKS_CUBE_BITBOARD_H

#include "Model/RubiksCube.h"

class RubiksCubeBitboard : public RubiksCube {
public:
    RubiksCubeBitboard();

    Color getColor(Face face, int row, int col) const override;
    StateArray getState() const override;
    void setState(const StateArray& state) override;

private:
    std::array<uint64_t, 3> words;

    Color getSticker(int index) const;
    void setSticker(int index, Color color);
};

#endif
