#!/bin/sh
set -e

cmake -S . -B build
cmake --build build

for input in tests/data/*; do
    ./build/baigraphs -i "$input" -o tests
done
