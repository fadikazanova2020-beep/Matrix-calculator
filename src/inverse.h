// Student 6 - inverse and divide
#ifndef INVERSE_H
#define INVERSE_H
#include "Matrix.h"
Matrix inverse(const Matrix& A);                  // throws if singular
Matrix divide(const Matrix& A, const Matrix& B);  // A * B^-1
#endif
