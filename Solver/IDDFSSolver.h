#ifndef RUBIKS_CUBE_SOLVER_SOLVER_IDDFS_SOLVER_H
#define RUBIKS_CUBE_SOLVER_SOLVER_IDDFS_SOLVER_H

#include "Model/RubiksCube.h"

#include <unordered_set>
#include <vector>

template <typename Cube>
class IDDFSSolver {
public:
    explicit IDDFSSolver(const Cube& cube, int maxDepth = 12)
        : start(cube), depthLimit(maxDepth), solved(false) {}

    std::vector<RubiksCube::Move> solve() {
        solved = false;

        for (int depth = 0; depth <= depthLimit; ++depth) {
            std::vector<RubiksCube::Move> path;
            std::unordered_set<std::string> pathStates;
            pathStates.insert(start.getHash());

            if (search(start, depth, RubiksCube::Move::U, false, path, pathStates)) {
                solved = true;
                return path;
            }
        }

        return {};
    }

    bool wasSolved() const {
        return solved;
    }

private:
    bool search(const Cube& cube,
                int remainingDepth,
                RubiksCube::Move lastMove,
                bool hasLastMove,
                std::vector<RubiksCube::Move>& path,
                std::unordered_set<std::string>& pathStates) {
        if (cube.isSolved()) {
            return true;
        }
        if (remainingDepth == 0) {
            return false;
        }

        for (RubiksCube::Move move : RubiksCube::allMoves()) {
            if (hasLastMove && RubiksCube::sameFace(lastMove, move)) {
                continue;
            }

            Cube next = cube;
            next.move(move);
            const std::string hash = next.getHash();
            if (pathStates.find(hash) != pathStates.end()) {
                continue;
            }

            path.push_back(move);
            pathStates.insert(hash);

            if (search(next, remainingDepth - 1, move, true, path, pathStates)) {
                return true;
            }

            pathStates.erase(hash);
            path.pop_back();
        }

        return false;
    }

    Cube start;
    int depthLimit;
    bool solved;
};

#endif
