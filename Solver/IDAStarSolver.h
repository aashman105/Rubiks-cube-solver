#ifndef RUBIKS_CUBE_SOLVER_SOLVER_IDA_STAR_SOLVER_H
#define RUBIKS_CUBE_SOLVER_SOLVER_IDA_STAR_SOLVER_H

#include "Model/RubiksCube.h"

#include <algorithm>
#include <limits>
#include <unordered_set>
#include <vector>

template <typename Cube, typename Heuristic>
class IDAStarSolver {
public:
    IDAStarSolver(const Cube& cube, const Heuristic& heuristic, int maxDepth = 20)
        : start(cube), patternHeuristic(heuristic), depthLimit(maxDepth), solved(false), nodesVisited(0) {}

    std::vector<RubiksCube::Move> solve() {
        solved = false;
        nodesVisited = 0;

        int bound = patternHeuristic.heuristic(start);
        std::vector<RubiksCube::Move> path;

        while (bound <= depthLimit) {
            std::unordered_set<std::string> pathStates;
            pathStates.insert(start.getHash());
            const int nextBound = search(start, 0, bound, RubiksCube::Move::U, false, path, pathStates);
            if (nextBound == kFound) {
                solved = true;
                return path;
            }
            if (nextBound == kInfinity) {
                break;
            }
            bound = nextBound;
        }

        return {};
    }

    bool wasSolved() const {
        return solved;
    }

    uint64_t visitedNodes() const {
        return nodesVisited;
    }

private:
    int search(const Cube& cube,
               int depth,
               int bound,
               RubiksCube::Move lastMove,
               bool hasLastMove,
               std::vector<RubiksCube::Move>& path,
               std::unordered_set<std::string>& pathStates) {
        ++nodesVisited;

        const int estimate = depth + patternHeuristic.heuristic(cube);
        if (estimate > bound) {
            return estimate;
        }
        if (cube.isSolved()) {
            return kFound;
        }

        int minimum = kInfinity;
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

            const int result = search(next, depth + 1, bound, move, true, path, pathStates);
            if (result == kFound) {
                return kFound;
            }
            minimum = std::min(minimum, result);

            pathStates.erase(hash);
            path.pop_back();
        }

        return minimum;
    }

    static const int kFound = -1;
    static const int kInfinity = std::numeric_limits<int>::max() / 4;

    Cube start;
    Heuristic patternHeuristic;
    int depthLimit;
    bool solved;
    uint64_t nodesVisited;
};

#endif
