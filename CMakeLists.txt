cmake_minimum_required(VERSION 3.10)

project(RubiksCubeSolver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

set(RUBIKS_MODEL_SOURCES
    Model/RubiksCube.cpp
    Model/RubiksCube1dArray.cpp
    Model/RubiksCube3dArray.cpp
    Model/RubiksCubeBitboard.cpp
)

add_executable(RubiksCubeSolver
    main.cpp
    ${RUBIKS_MODEL_SOURCES}
)

add_executable(RubiksCubeTests
    tests.cpp
    ${RUBIKS_MODEL_SOURCES}
)
