# Rubik's Cube Solver

Created by **Aashman**.

A high-performance Rubik's Cube solver written in modern C++. The project is inspired by Korf's IDA* approach and follows a modular layout with multiple cube representations, classic graph-search solvers, and a bounded corner-pattern database heuristic.

## Features

- Multiple cube models:
  - 3D array representation
  - 1D array representation
  - Packed bitboard-style representation
- Solver algorithms:
  - Depth-First Search (DFS)
  - Breadth-First Search (BFS)
  - Iterative Deepening DFS (IDDFS)
  - Iterative Deepening A* (IDA*) with a pattern database heuristic
- Random scrambling with standard Rubik's Cube moves.
- Clean project structure that is easy to extend.
- Small test harness for move correctness and solver verification.

## Project Structure

| Path | Purpose |
| --- | --- |
| `main.cpp` | Demo entry point and solver showcase |
| `tests.cpp` | Lightweight correctness tests |
| `Model/` | Cube representations and move engine |
| `Solver/` | BFS, DFS, IDDFS, and IDA* solvers |
| `PatternDatabases/` | Bounded corner pattern database and heuristics |
| `CMakeLists.txt` | CMake build configuration |
| `build.ps1` | Simple Windows build script using `g++` |
| `test.ps1` | Simple Windows test script using `g++` |

## Prerequisites

Install at least one C++17-compatible toolchain:

- GCC / MinGW, Clang, or MSVC
- Optional: CMake 3.10 or newer
- Optional: Ninja or another CMake generator

## Build and Run on Windows

From the project folder:

```powershell
.\build.ps1
.\build\RubiksCubeSolver.exe
```

Run tests:

```powershell
.\test.ps1
```

## Build with CMake

```powershell
mkdir build
cd build
cmake ..
cmake --build .
.\RubiksCubeSolver.exe
```

## Notes

The corner-pattern database in this version is intentionally bounded so the demo starts quickly on normal laptops. You can increase the depth in `main.cpp` for a stronger heuristic, or replace it with a file-backed full corner database if you want to explore larger Korf-style searches.

## Acknowledgments

- Inspired by Richard Korf's optimal Rubik's Cube solving work.
- Project layout inspired by `piyush932/Rubiks-Cube-Solver-Using-Korfs-IDA-Algo`.
