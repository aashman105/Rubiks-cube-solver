#ifndef RUBIKS_CUBE_SOLVER_MODEL_RUBIKS_CUBE_H
#define RUBIKS_CUBE_SOLVER_MODEL_RUBIKS_CUBE_H

#include <array>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

class RubiksCube {
public:
    enum class Color : uint8_t {
        WHITE = 0,
        ORANGE = 1,
        GREEN = 2,
        RED = 3,
        BLUE = 4,
        YELLOW = 5
    };

    enum class Face : int {
        UP = 0,
        LEFT = 1,
        FRONT = 2,
        RIGHT = 3,
        BACK = 4,
        DOWN = 5
    };

    enum class Move : int {
        U = 0, Ui, U2,
        D, Di, D2,
        L, Li, L2,
        R, Ri, R2,
        F, Fi, F2,
        B, Bi, B2
    };

    using StateArray = std::array<Color, 54>;

    virtual ~RubiksCube() = default;

    virtual Color getColor(Face face, int row, int col) const = 0;
    virtual StateArray getState() const = 0;
    virtual void setState(const StateArray& state) = 0;

    RubiksCube& move(Move move);
    bool isSolved() const;
    std::string getHash() const;
    void print(std::ostream& out = std::cout) const;

    std::vector<Move> randomShuffle(int moveCount, uint32_t seed = 0);

    static StateArray solvedState();
    static const std::vector<Move>& allMoves();
    static std::string moveToString(Move move);
    static std::string movesToString(const std::vector<Move>& moves);
    static Move inverse(Move move);
    static Face faceOf(Move move);
    static bool sameFace(Move first, Move second);
    static char colorToChar(Color color);

    static void applyMove(StateArray& state, Move move);
    static std::string encodeState(const StateArray& state);
    static std::string cornerPatternHash(const StateArray& state);
    static int misplacedStickerLowerBound(const StateArray& state);
};

#endif
