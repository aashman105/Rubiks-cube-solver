$ErrorActionPreference = "Stop"

New-Item -ItemType Directory -Force -Path "build" | Out-Null

$sources = @(
    "main.cpp",
    "Model/RubiksCube.cpp",
    "Model/RubiksCube1dArray.cpp",
    "Model/RubiksCube3dArray.cpp",
    "Model/RubiksCubeBitboard.cpp"
)

g++ -std=c++17 -O2 -Wall -Wextra -I. $sources -o "build/RubiksCubeSolver.exe"
if ($LASTEXITCODE -ne 0) {
    throw "Build failed with exit code $LASTEXITCODE"
}

Write-Host "Built build/RubiksCubeSolver.exe"
