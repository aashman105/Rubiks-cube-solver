#include "Model/RubiksCubeBitboard.h"

RubiksCubeBitboard::RubiksCubeBitboard() : words{{0, 0, 0}} {
    setState(RubiksCube::solvedState());
}

RubiksCube::Color RubiksCubeBitboard::getColor(Face face, int row, int col) const {
    return getSticker(static_cast<int>(face) * 9 + row * 3 + col);
}

RubiksCube::StateArray RubiksCubeBitboard::getState() const {
    StateArray state{};
    for (int index = 0; index < 54; ++index) {
        state[static_cast<size_t>(index)] = getSticker(index);
    }
    return state;
}

void RubiksCubeBitboard::setState(const StateArray& state) {
    words = {{0, 0, 0}};
    for (int index = 0; index < 54; ++index) {
        setSticker(index, state[static_cast<size_t>(index)]);
    }
}

RubiksCube::Color RubiksCubeBitboard::getSticker(int index) const {
    const int bit = index * 3;
    const int wordIndex = bit / 64;
    const int offset = bit % 64;
    uint64_t value = (words[static_cast<size_t>(wordIndex)] >> offset) & 0x7ULL;

    if (offset > 61) {
        const int carriedBits = offset + 3 - 64;
        const uint64_t high = words[static_cast<size_t>(wordIndex + 1)] & ((1ULL << carriedBits) - 1ULL);
        value |= high << (3 - carriedBits);
    }

    return static_cast<Color>(value);
}

void RubiksCubeBitboard::setSticker(int index, Color color) {
    const int bit = index * 3;
    const int wordIndex = bit / 64;
    const int offset = bit % 64;
    const uint64_t value = static_cast<uint64_t>(color) & 0x7ULL;

    words[static_cast<size_t>(wordIndex)] &= ~(0x7ULL << offset);
    words[static_cast<size_t>(wordIndex)] |= value << offset;

    if (offset > 61) {
        const int carriedBits = offset + 3 - 64;
        words[static_cast<size_t>(wordIndex + 1)] &= ~((1ULL << carriedBits) - 1ULL);
        words[static_cast<size_t>(wordIndex + 1)] |= value >> (3 - carriedBits);
    }
}
