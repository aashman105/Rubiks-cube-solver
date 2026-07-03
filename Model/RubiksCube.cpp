#include "Model/RubiksCube.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <random>
#include <sstream>
#include <stdexcept>

namespace {
struct Vec3 {
    int x;
    int y;
    int z;
};

struct Sticker {
    Vec3 position;
    Vec3 normal;
};

int idx(RubiksCube::Face face, int row, int col) {
    return static_cast<int>(face) * 9 + row * 3 + col;
}

Sticker stickerFromIndex(int index) {
    const int face = index / 9;
    const int spot = index % 9;
    const int row = spot / 3;
    const int col = spot % 3;

    switch (static_cast<RubiksCube::Face>(face)) {
        case RubiksCube::Face::UP:
            return {{col - 1, 1, row - 1}, {0, 1, 0}};
        case RubiksCube::Face::LEFT:
            return {{-1, 1 - row, col - 1}, {-1, 0, 0}};
        case RubiksCube::Face::FRONT:
            return {{col - 1, 1 - row, 1}, {0, 0, 1}};
        case RubiksCube::Face::RIGHT:
            return {{1, 1 - row, 1 - col}, {1, 0, 0}};
        case RubiksCube::Face::BACK:
            return {{1 - col, 1 - row, -1}, {0, 0, -1}};
        case RubiksCube::Face::DOWN:
            return {{col - 1, -1, 1 - row}, {0, -1, 0}};
    }

    throw std::runtime_error("Invalid sticker index");
}

int indexFromSticker(const Sticker& sticker) {
    const Vec3& p = sticker.position;
    const Vec3& n = sticker.normal;

    if (n.y == 1) {
        return idx(RubiksCube::Face::UP, p.z + 1, p.x + 1);
    }
    if (n.x == -1) {
        return idx(RubiksCube::Face::LEFT, 1 - p.y, p.z + 1);
    }
    if (n.z == 1) {
        return idx(RubiksCube::Face::FRONT, 1 - p.y, p.x + 1);
    }
    if (n.x == 1) {
        return idx(RubiksCube::Face::RIGHT, 1 - p.y, 1 - p.z);
    }
    if (n.z == -1) {
        return idx(RubiksCube::Face::BACK, 1 - p.y, 1 - p.x);
    }
    if (n.y == -1) {
        return idx(RubiksCube::Face::DOWN, 1 - p.z, p.x + 1);
    }

    throw std::runtime_error("Invalid sticker normal");
}

Vec3 rotateAroundAxis(Vec3 value, char axis, int sign) {
    if (sign != 1 && sign != -1) {
        throw std::runtime_error("Rotation sign must be 1 or -1");
    }

    if (axis == 'x') {
        return sign == 1 ? Vec3{value.x, -value.z, value.y}
                         : Vec3{value.x, value.z, -value.y};
    }
    if (axis == 'y') {
        return sign == 1 ? Vec3{value.z, value.y, -value.x}
                         : Vec3{-value.z, value.y, value.x};
    }
    if (axis == 'z') {
        return sign == 1 ? Vec3{-value.y, value.x, value.z}
                         : Vec3{value.y, -value.x, value.z};
    }

    throw std::runtime_error("Invalid rotation axis");
}

struct TurnInfo {
    char axis;
    int layer;
    int clockwiseSign;
};

TurnInfo turnInfoForFace(RubiksCube::Face face) {
    switch (face) {
        case RubiksCube::Face::UP:
            return {'y', 1, -1};
        case RubiksCube::Face::DOWN:
            return {'y', -1, 1};
        case RubiksCube::Face::LEFT:
            return {'x', -1, 1};
        case RubiksCube::Face::RIGHT:
            return {'x', 1, -1};
        case RubiksCube::Face::FRONT:
            return {'z', 1, -1};
        case RubiksCube::Face::BACK:
            return {'z', -1, 1};
    }

    throw std::runtime_error("Invalid face");
}

bool isInLayer(const Vec3& position, const TurnInfo& info) {
    if (info.axis == 'x') {
        return position.x == info.layer;
    }
    if (info.axis == 'y') {
        return position.y == info.layer;
    }
    return position.z == info.layer;
}

void applyQuarterTurn(RubiksCube::StateArray& state, RubiksCube::Face face, bool clockwise) {
    const RubiksCube::StateArray before = state;
    const TurnInfo info = turnInfoForFace(face);
    const int sign = clockwise ? info.clockwiseSign : -info.clockwiseSign;

    for (int source = 0; source < 54; ++source) {
        Sticker sticker = stickerFromIndex(source);
        if (isInLayer(sticker.position, info)) {
            sticker.position = rotateAroundAxis(sticker.position, info.axis, sign);
            sticker.normal = rotateAroundAxis(sticker.normal, info.axis, sign);
        }

        const int target = indexFromSticker(sticker);
        state[target] = before[source];
    }
}

int turnCount(RubiksCube::Move move) {
    const int value = static_cast<int>(move);
    const int variant = value % 3;
    if (variant == 0) {
        return 1;
    }
    if (variant == 1) {
        return -1;
    }
    return 2;
}

const int kCornerStickerIndices[] = {
    0, 2, 6, 8,
    9, 11, 15, 17,
    18, 20, 24, 26,
    27, 29, 33, 35,
    36, 38, 42, 44,
    45, 47, 51, 53
};
}

RubiksCube& RubiksCube::move(Move moveToApply) {
    StateArray state = getState();
    applyMove(state, moveToApply);
    setState(state);
    return *this;
}

bool RubiksCube::isSolved() const {
    const StateArray state = getState();
    for (int face = 0; face < 6; ++face) {
        const Color expected = state[face * 9 + 4];
        for (int cell = 0; cell < 9; ++cell) {
            if (state[face * 9 + cell] != expected) {
                return false;
            }
        }
    }
    return true;
}

std::string RubiksCube::getHash() const {
    return encodeState(getState());
}

void RubiksCube::print(std::ostream& out) const {
    const StateArray state = getState();

    auto printFaceRow = [&](Face face, int row) {
        for (int col = 0; col < 3; ++col) {
            out << colorToChar(state[idx(face, row, col)]) << ' ';
        }
    };

    for (int row = 0; row < 3; ++row) {
        out << "      ";
        printFaceRow(Face::UP, row);
        out << '\n';
    }

    for (int row = 0; row < 3; ++row) {
        printFaceRow(Face::LEFT, row);
        out << " ";
        printFaceRow(Face::FRONT, row);
        out << " ";
        printFaceRow(Face::RIGHT, row);
        out << " ";
        printFaceRow(Face::BACK, row);
        out << '\n';
    }

    for (int row = 0; row < 3; ++row) {
        out << "      ";
        printFaceRow(Face::DOWN, row);
        out << '\n';
    }
}

std::vector<RubiksCube::Move> RubiksCube::randomShuffle(int moveCount, uint32_t seed) {
    std::vector<Move> scramble;
    scramble.reserve(static_cast<size_t>(std::max(0, moveCount)));

    std::mt19937 generator(seed == 0 ? std::random_device{}() : seed);
    std::uniform_int_distribution<int> distribution(0, static_cast<int>(allMoves().size()) - 1);

    Move previous = Move::U;
    bool hasPrevious = false;
    for (int i = 0; i < moveCount; ++i) {
        Move next = Move::U;
        do {
            next = allMoves()[static_cast<size_t>(distribution(generator))];
        } while (hasPrevious && sameFace(previous, next));

        move(next);
        scramble.push_back(next);
        previous = next;
        hasPrevious = true;
    }

    return scramble;
}

RubiksCube::StateArray RubiksCube::solvedState() {
    StateArray state{};
    for (int face = 0; face < 6; ++face) {
        for (int cell = 0; cell < 9; ++cell) {
            state[face * 9 + cell] = static_cast<Color>(face);
        }
    }
    return state;
}

const std::vector<RubiksCube::Move>& RubiksCube::allMoves() {
    static const std::vector<Move> moves = {
        Move::U, Move::Ui, Move::U2,
        Move::D, Move::Di, Move::D2,
        Move::L, Move::Li, Move::L2,
        Move::R, Move::Ri, Move::R2,
        Move::F, Move::Fi, Move::F2,
        Move::B, Move::Bi, Move::B2
    };
    return moves;
}

std::string RubiksCube::moveToString(Move move) {
    switch (move) {
        case Move::U: return "U";
        case Move::Ui: return "U'";
        case Move::U2: return "U2";
        case Move::D: return "D";
        case Move::Di: return "D'";
        case Move::D2: return "D2";
        case Move::L: return "L";
        case Move::Li: return "L'";
        case Move::L2: return "L2";
        case Move::R: return "R";
        case Move::Ri: return "R'";
        case Move::R2: return "R2";
        case Move::F: return "F";
        case Move::Fi: return "F'";
        case Move::F2: return "F2";
        case Move::B: return "B";
        case Move::Bi: return "B'";
        case Move::B2: return "B2";
    }
    return "?";
}

std::string RubiksCube::movesToString(const std::vector<Move>& moves) {
    if (moves.empty()) {
        return "(none)";
    }

    std::ostringstream out;
    for (size_t i = 0; i < moves.size(); ++i) {
        if (i != 0) {
            out << ' ';
        }
        out << moveToString(moves[i]);
    }
    return out.str();
}

RubiksCube::Move RubiksCube::inverse(Move move) {
    switch (move) {
        case Move::U: return Move::Ui;
        case Move::Ui: return Move::U;
        case Move::U2: return Move::U2;
        case Move::D: return Move::Di;
        case Move::Di: return Move::D;
        case Move::D2: return Move::D2;
        case Move::L: return Move::Li;
        case Move::Li: return Move::L;
        case Move::L2: return Move::L2;
        case Move::R: return Move::Ri;
        case Move::Ri: return Move::R;
        case Move::R2: return Move::R2;
        case Move::F: return Move::Fi;
        case Move::Fi: return Move::F;
        case Move::F2: return Move::F2;
        case Move::B: return Move::Bi;
        case Move::Bi: return Move::B;
        case Move::B2: return Move::B2;
    }
    return Move::U;
}

RubiksCube::Face RubiksCube::faceOf(Move move) {
    switch (move) {
        case Move::U:
        case Move::Ui:
        case Move::U2:
            return Face::UP;
        case Move::D:
        case Move::Di:
        case Move::D2:
            return Face::DOWN;
        case Move::L:
        case Move::Li:
        case Move::L2:
            return Face::LEFT;
        case Move::R:
        case Move::Ri:
        case Move::R2:
            return Face::RIGHT;
        case Move::F:
        case Move::Fi:
        case Move::F2:
            return Face::FRONT;
        case Move::B:
        case Move::Bi:
        case Move::B2:
            return Face::BACK;
    }
    return Face::UP;
}

bool RubiksCube::sameFace(Move first, Move second) {
    return faceOf(first) == faceOf(second);
}

char RubiksCube::colorToChar(Color color) {
    switch (color) {
        case Color::WHITE: return 'W';
        case Color::ORANGE: return 'O';
        case Color::GREEN: return 'G';
        case Color::RED: return 'R';
        case Color::BLUE: return 'B';
        case Color::YELLOW: return 'Y';
    }
    return '?';
}

void RubiksCube::applyMove(StateArray& state, Move move) {
    const Face face = faceOf(move);
    const int turns = turnCount(move);
    if (turns == 2) {
        applyQuarterTurn(state, face, true);
        applyQuarterTurn(state, face, true);
    } else {
        applyQuarterTurn(state, face, turns > 0);
    }
}

std::string RubiksCube::encodeState(const StateArray& state) {
    std::string encoded;
    encoded.reserve(state.size());
    for (Color color : state) {
        encoded.push_back(static_cast<char>('0' + static_cast<int>(color)));
    }
    return encoded;
}

std::string RubiksCube::cornerPatternHash(const StateArray& state) {
    std::string encoded;
    encoded.reserve(sizeof(kCornerStickerIndices) / sizeof(kCornerStickerIndices[0]));
    for (int index : kCornerStickerIndices) {
        encoded.push_back(static_cast<char>('0' + static_cast<int>(state[static_cast<size_t>(index)])));
    }
    return encoded;
}

int RubiksCube::misplacedStickerLowerBound(const StateArray& state) {
    int misplaced = 0;
    const StateArray solved = solvedState();
    for (size_t i = 0; i < state.size(); ++i) {
        if (state[i] != solved[i]) {
            ++misplaced;
        }
    }

    return (misplaced + 19) / 20;
}
