// Student 3 - add, subtract, multiply
#include "arithmetic.h"
#include <stdexcept>

static void requireSameSize(const Matrix& A, const Matrix& B) {
    if (A.rows() != B.rows() || A.cols() != B.cols())
        throw std::invalid_argument("size mismatch");
}

Matrix add(const Matrix& A, const Matrix& B) {
    requireSameSize(A, B);
    Matrix R(A.rows(), A.cols());
    for (int r = 0; r < A.rows(); ++r)
        for (int c = 0; c < A.cols(); ++c)
            R.set(r, c, A.get(r, c) + B.get(r, c));
    return R;
}

Matrix subtract(const Matrix& A, const Matrix& B) {
    requireSameSize(A, B);
    Matrix R(A.rows(), A.cols());
    for (int r = 0; r < A.rows(); ++r)
        for (int c = 0; c < A.cols(); ++c)
            R.set(r, c, A.get(r, c) - B.get(r, c));
    return R;
}

Matrix multiply(const Matrix& A, const Matrix& B) {
    if (A.cols() != B.rows()) throw std::invalid_argument("size mismatch");
    Matrix R(A.rows(), B.cols());
    for (int r = 0; r < A.rows(); ++r)
        for (int c = 0; c < B.cols(); ++c) {
            Complex sum;
            for (int k = 0; k < A.cols(); ++k)
                sum = sum + A.get(r, k) * B.get(k, c);
            R.set(r, c, sum);
        }
    return R;
}
