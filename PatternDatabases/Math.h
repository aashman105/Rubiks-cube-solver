#ifndef RUBIKS_CUBE_SOLVER_PATTERN_DATABASES_MATH_H
#define RUBIKS_CUBE_SOLVER_PATTERN_DATABASES_MATH_H

#include <array>
#include <cstdint>

namespace PatternDatabaseMath {

inline uint64_t factorial(int n) {
    uint64_t answer = 1;
    for (int value = 2; value <= n; ++value) {
        answer *= static_cast<uint64_t>(value);
    }
    return answer;
}

template <size_t N>
uint64_t permutationRank(const std::array<int, N>& permutation) {
    uint64_t rank = 0;
    for (size_t i = 0; i < N; ++i) {
        int smallerToRight = 0;
        for (size_t j = i + 1; j < N; ++j) {
            if (permutation[j] < permutation[i]) {
                ++smallerToRight;
            }
        }
        rank += static_cast<uint64_t>(smallerToRight) * factorial(static_cast<int>(N - i - 1));
    }
    return rank;
}

}  // namespace PatternDatabaseMath

#endif
