#ifndef RUBIKS_CUBE_SOLVER_SOLVER_BFS_SOLVER_H
#define RUBIKS_CUBE_SOLVER_SOLVER_BFS_SOLVER_H

#include "Model/RubiksCube.h"
#include "Solver/SearchNode.h"

#include <queue>
#include <unordered_set>
#include <vector>

template <typename Cube>
class BFSSolver {
public:
    explicit BFSSolver(const Cube& cube, int maxDepth = 8)
        : start(cube), depthLimit(maxDepth), solved(false) {}

    std::vector<RubiksCube::Move> solve() {
        solved = false;
        if (start.isSolved()) {
            solved = true;
            return {};
        }

        std::queue<SearchNode<Cube>> queue;
        std::unordered_set<std::string> visited;

        queue.emplace(start, std::vector<RubiksCube::Move>{}, RubiksCube::Move::U, false);
        visited.insert(start.getHash());

        while (!queue.empty()) {
            SearchNode<Cube> node = queue.front();
            queue.pop();

            if (static_cast<int>(node.path.size()) >= depthLimit) {
                continue;
            }

            for (RubiksCube::Move move : RubiksCube::allMoves()) {
                if (node.hasLastMove && RubiksCube::sameFace(node.lastMove, move)) {
                    continue;
                }

                Cube next = node.cube;
                next.move(move);
                const std::string hash = next.getHash();
                if (visited.find(hash) != visited.end()) {
                    continue;
                }

                std::vector<RubiksCube::Move> path = node.path;
                path.push_back(move);

                if (next.isSolved()) {
                    solved = true;
                    return path;
                }

                visited.insert(hash);
                queue.emplace(next, path, move, true);
            }
        }

        return {};
    }

    bool wasSolved() const {
        return solved;
    }

private:
    Cube start;
    int depthLimit;
    bool solved;
};

#endif
