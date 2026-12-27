#!/bin/sh
# Builds the program and every test
set -e

F="-std=c++11 -Wall -Wextra -O2 -Isrc"

LIB="src/Complex.cpp src/Matrix.cpp src/arithmetic.cpp src/power_transpose.cpp src/determinant.cpp src/inverse.cpp"

g++ $F src/main.cpp $LIB -o matrix

for t in complex matrix arithmetic transpose determinant inverse; do
    echo "=== test_$t ==="
    g++ $F tests/test_$t.cpp $LIB -o test_$t
    ./test_$t
done
