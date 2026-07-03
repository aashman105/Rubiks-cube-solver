$ErrorActionPreference = "Stop"

New-Item -ItemType Directory -Force -Path "build" | Out-Null

$sources = @(
    "tests.cpp",
    "Model/RubiksCube.cpp",
    "Model/RubiksCube1dArray.cpp",
    "Model/RubiksCube3dArray.cpp",
    "Model/RubiksCubeBitboard.cpp"
)

g++ -std=c++17 -O2 -Wall -Wextra -I. $sources -o "build/RubiksCubeTests.exe"
if ($LASTEXITCODE -ne 0) {
    throw "Test build failed with exit code $LASTEXITCODE"
}

& ".\build\RubiksCubeTests.exe"
if ($LASTEXITCODE -ne 0) {
    throw "Tests failed with exit code $LASTEXITCODE"
}
