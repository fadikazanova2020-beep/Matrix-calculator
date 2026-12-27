// Student 2 - Matrix class, input parsing and output format
#ifndef MATRIX_H
#define MATRIX_H
#include <string>
#include <vector>
#include "Complex.h"

class Matrix {
private:
    int nRows;
    int nCols;
    std::vector<Complex> data;          // stored row by row
public:
    static const int MAX_SIZE = 100;
    Matrix(int rows, int cols);         // all zeros
    int rows() const;
    int cols() const;
    bool isSquare() const;
    Complex get(int r, int c) const;
    void set(int r, int c, const Complex& value);
    std::string toString() const;       // "[1 2;3 4]"
    static Matrix parse(const std::string& text); // throws on bad input
    static Matrix identity(int n);
};

// removes spaces, tabs and \r\n from both ends
std::string trim(const std::string& s);
#endif
