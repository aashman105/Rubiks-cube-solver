#include "Model/RubiksCube1dArray.h"
#include "Model/RubiksCube3dArray.h"
#include "Model/RubiksCubeBitboard.h"
#include "PatternDatabases/CornerPatternDatabase.h"
#include "Solver/BFSSolver.h"
#include "Solver/IDAStarSolver.h"
#include "Solver/IDDFSSolver.h"

#include <iostream>
#include <vector>

template <typename Cube>
void applyMoves(Cube& cube, const std::vector<RubiksCube::Move>& moves) {
    for (RubiksCube::Move move : moves) {
        cube.move(move);
    }
}

int main() {
    std::cout << "Rubik's Cube Solver by Aashman\n";
    std::cout << "--------------------------------\n\n";

    RubiksCube3dArray cube;
    const std::vector<RubiksCube::Move> scramble = cube.randomShuffle(5, 42);

    std::cout << "Scramble: " << RubiksCube::movesToString(scramble) << "\n\n";
    std::cout << "Scrambled cube:\n";
    cube.print();
    std::cout << '\n';

    CornerPatternDatabase database;
    database.build<RubiksCube1dArray>(4);
    std::cout << "Corner pattern database depth: " << database.maxDepth()
              << " | entries: " << database.size() << "\n\n";

    IDAStarSolver<RubiksCube3dArray, CornerPatternDatabase> idaStar(cube, database, 12);
    const std::vector<RubiksCube::Move> solution = idaStar.solve();

    if (!idaStar.wasSolved()) {
        std::cout << "IDA* could not solve within the configured depth limit.\n";
        return 1;
    }

    std::cout << "IDA* solution: " << RubiksCube::movesToString(solution) << "\n";
    std::cout << "Moves: " << solution.size() << "\n";
    std::cout << "Nodes visited: " << idaStar.visitedNodes() << "\n\n";

    applyMoves(cube, solution);
    std::cout << "Solved after applying solution? " << (cube.isSolved() ? "yes" : "no") << "\n\n";

    RubiksCube1dArray shortScramble;
    shortScramble.move(RubiksCube::Move::R).move(RubiksCube::Move::U).move(RubiksCube::Move::Fi);

    BFSSolver<RubiksCube1dArray> bfs(shortScramble, 6);
    const std::vector<RubiksCube::Move> bfsSolution = bfs.solve();
    std::cout << "BFS check on a 3-move scramble: "
              << (bfs.wasSolved() ? RubiksCube::movesToString(bfsSolution) : "not found")
              << "\n";

    RubiksCubeBitboard bitboardShortScramble;
    bitboardShortScramble.setState(shortScramble.getState());

    IDDFSSolver<RubiksCubeBitboard> iddfs(bitboardShortScramble, 6);
    const std::vector<RubiksCube::Move> iddfsSolution = iddfs.solve();
    std::cout << "IDDFS check with bitboard model: "
              << (iddfs.wasSolved() ? RubiksCube::movesToString(iddfsSolution) : "not found")
              << "\n";

    return 0;
}
