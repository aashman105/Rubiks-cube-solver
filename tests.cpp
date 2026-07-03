#include "Model/RubiksCube1dArray.h"
#include "Model/RubiksCube3dArray.h"
#include "Model/RubiksCubeBitboard.h"
#include "PatternDatabases/CornerPatternDatabase.h"
#include "Solver/BFSSolver.h"
#include "Solver/IDAStarSolver.h"

#include <cassert>
#include <iostream>
#include <vector>

template <typename Cube>
void requireMoveInverses() {
    for (RubiksCube::Move move : RubiksCube::allMoves()) {
        Cube cube;
        cube.move(move).move(RubiksCube::inverse(move));
        assert(cube.isSolved());
    }
}

template <typename Cube>
void requireFourQuarterTurnsSolve() {
    const std::vector<RubiksCube::Move> quarterTurns = {
        RubiksCube::Move::U,
        RubiksCube::Move::D,
        RubiksCube::Move::L,
        RubiksCube::Move::R,
        RubiksCube::Move::F,
        RubiksCube::Move::B
    };

    for (RubiksCube::Move move : quarterTurns) {
        Cube cube;
        cube.move(move).move(move).move(move).move(move);
        assert(cube.isSolved());
    }
}

template <typename A, typename B>
void requireModelParity() {
    A first;
    B second;

    const std::vector<RubiksCube::Move> moves = {
        RubiksCube::Move::R,
        RubiksCube::Move::U,
        RubiksCube::Move::Fi,
        RubiksCube::Move::D2,
        RubiksCube::Move::L,
        RubiksCube::Move::B
    };

    for (RubiksCube::Move move : moves) {
        first.move(move);
        second.move(move);
    }

    assert(first.getHash() == second.getHash());
}

int main() {
    requireMoveInverses<RubiksCube1dArray>();
    requireMoveInverses<RubiksCube3dArray>();
    requireMoveInverses<RubiksCubeBitboard>();

    requireFourQuarterTurnsSolve<RubiksCube1dArray>();
    requireFourQuarterTurnsSolve<RubiksCube3dArray>();
    requireFourQuarterTurnsSolve<RubiksCubeBitboard>();

    requireModelParity<RubiksCube1dArray, RubiksCube3dArray>();
    requireModelParity<RubiksCube1dArray, RubiksCubeBitboard>();

    RubiksCube1dArray cube;
    cube.move(RubiksCube::Move::R).move(RubiksCube::Move::U).move(RubiksCube::Move::Fi);

    BFSSolver<RubiksCube1dArray> bfs(cube, 6);
    const std::vector<RubiksCube::Move> bfsSolution = bfs.solve();
    assert(bfs.wasSolved());

    for (RubiksCube::Move move : bfsSolution) {
        cube.move(move);
    }
    assert(cube.isSolved());

    RubiksCube3dArray idaCube;
    idaCube.move(RubiksCube::Move::F).move(RubiksCube::Move::R).move(RubiksCube::Move::U);

    CornerPatternDatabase database;
    database.build<RubiksCube1dArray>(4);

    IDAStarSolver<RubiksCube3dArray, CornerPatternDatabase> idaStar(idaCube, database, 8);
    const std::vector<RubiksCube::Move> idaSolution = idaStar.solve();
    assert(idaStar.wasSolved());

    for (RubiksCube::Move move : idaSolution) {
        idaCube.move(move);
    }
    assert(idaCube.isSolved());

    std::cout << "All Rubik's Cube solver tests passed.\n";
    return 0;
}
