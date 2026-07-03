#ifndef RUBIKS_CUBE_SOLVER_SOLVER_DFS_SOLVER_H
#define RUBIKS_CUBE_SOLVER_SOLVER_DFS_SOLVER_H

#include "Model/RubiksCube.h"

#include <unordered_set>
#include <vector>

template <typename Cube>
class DFSSolver {
public:
    explicit DFSSolver(const Cube& cube, int maxDepth = 8)
        : start(cube), depthLimit(maxDepth), solved(false) {}

    std::vector<RubiksCube::Move> solve() {
        solved = false;
        std::vector<RubiksCube::Move> path;
        std::unordered_set<std::string> pathStates;
        pathStates.insert(start.getHash());

        if (search(start, depthLimit, RubiksCube::Move::U, false, path, pathStates)) {
            solved = true;
            return path;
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
