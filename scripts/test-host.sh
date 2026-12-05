#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
g++ -std=c++17 -g -Wall -Wextra -Werror -Isrc tests/core_tests.cpp src/animation/*.cpp src/ui/*.cpp src/pet/*.cpp src/input/GestureRecognizer.cpp src/storage/PetRecord.cpp -o artifacts/core-host
./artifacts/core-host
