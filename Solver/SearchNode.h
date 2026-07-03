#ifndef RUBIKS_CUBE_SOLVER_SOLVER_SEARCH_NODE_H
#define RUBIKS_CUBE_SOLVER_SOLVER_SEARCH_NODE_H

#include "Model/RubiksCube.h"

#include <vector>

template <typename Cube>
struct SearchNode {
    Cube cube;
    std::vector<RubiksCube::Move> path;
    RubiksCube::Move lastMove;
    bool hasLastMove;

    SearchNode(const Cube& cubeValue,
               const std::vector<RubiksCube::Move>& pathValue,
               RubiksCube::Move lastMoveValue,
               bool hasLastMoveValue)
        : cube(cubeValue),
          path(pathValue),
          lastMove(lastMoveValue),
          hasLastMove(hasLastMoveValue) {}
};

#endif
