// Student 4 - power and transpose
#ifndef POWER_TRANSPOSE_H
#define POWER_TRANSPOSE_H
#include <string>
#include "Matrix.h"
Matrix transpose(const Matrix& A);
Matrix power(const Matrix& A, long long x);          // A^x, x >= 1
long long parsePower(const std::string& text);       // throws if not a positive integer
#endif
