#ifndef RUBIKS_CUBE_SOLVER_PATTERN_DATABASES_CORNER_PATTERN_DATABASE_H
#define RUBIKS_CUBE_SOLVER_PATTERN_DATABASES_CORNER_PATTERN_DATABASE_H

#include "Model/RubiksCube.h"
#include "Solver/SearchNode.h"

#include <algorithm>
#include <cstdint>
#include <queue>
#include <string>
#include <unordered_map>

class CornerPatternDatabase {
public:
    CornerPatternDatabase() : generatedDepth(0) {}

    template <typename Cube>
    void build(int maxDepth) {
        generatedDepth = maxDepth;
        depths.clear();

        Cube solved;
        const std::string solvedPattern = RubiksCube::cornerPatternHash(solved.getState());
        depths[solvedPattern] = 0;

        std::queue<SearchNode<Cube>> queue;
        queue.emplace(solved, std::vector<RubiksCube::Move>{}, RubiksCube::Move::U, false);

        while (!queue.empty()) {
            SearchNode<Cube> node = queue.front();
            queue.pop();

            const int currentDepth = static_cast<int>(node.path.size());
            if (currentDepth >= maxDepth) {
                continue;
            }

            for (RubiksCube::Move move : RubiksCube::allMoves()) {
                if (node.hasLastMove && RubiksCube::sameFace(node.lastMove, move)) {
                    continue;
                }

                Cube next = node.cube;
                next.move(move);

                const std::string pattern = RubiksCube::cornerPatternHash(next.getState());
                if (depths.find(pattern) != depths.end()) {
                    continue;
                }

                std::vector<RubiksCube::Move> path = node.path;
                path.push_back(move);
                depths[pattern] = static_cast<uint8_t>(currentDepth + 1);
                queue.emplace(next, path, move, true);
            }
        }
    }

    template <typename Cube>
    int heuristic(const Cube& cube) const {
        const std::string pattern = RubiksCube::cornerPatternHash(cube.getState());
        const auto it = depths.find(pattern);
        const int patternBound = it == depths.end() ? 0 : static_cast<int>(it->second);
        const int stickerBound = RubiksCube::misplacedStickerLowerBound(cube.getState());
        return std::max(patternBound, stickerBound);
    }

    size_t size() const {
        return depths.size();
    }

    int maxDepth() const {
        return generatedDepth;
    }

private:
    std::unordered_map<std::string, uint8_t> depths;
    int generatedDepth;
};

#endif
