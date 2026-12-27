#!/bin/sh
# Builds the program and every test (Linux / Mac / Git Bash)
set -e
F="-std=c++11 -Wall -Wextra -O2"
LIB="Complex.cpp Matrix.cpp arithmetic.cpp power_transpose.cpp determinant.cpp inverse.cpp"
g++ $F main.cpp $LIB -o matrix
for t in complex matrix arithmetic transpose determinant inverse; do
  echo "== test_$t =="
  g++ $F test_$t.cpp $LIB -o test_$t
  ./test_$t
done
