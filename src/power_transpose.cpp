// Student 4 - power and transpose
#include "power_transpose.h"
#include "arithmetic.h"
#include <stdexcept>

Matrix transpose(const Matrix& A) {
    Matrix R(A.cols(), A.rows());
    for (int r = 0; r < A.rows(); ++r)
        for (int c = 0; c < A.cols(); ++c)
            R.set(c, r, A.get(r, c));       // no conjugate
    return R;
}

long long parsePower(const std::string& text) {
    std::string s = trim(text);
    // digits only: rejects -2, 2.5, 1e3, abc
    if (s.empty() || s.size() > 18 || s.find_first_not_of("0123456789") != std::string::npos)
        throw std::invalid_argument("power must be a positive integer");
    long long x = std::stoll(s);
    if (x < 1) throw std::invalid_argument("power must be a positive integer");
    return x;
}

// Fast power (repeated squaring): about log2(x) steps instead of x
Matrix power(const Matrix& A, long long x) {
    if (!A.isSquare()) throw std::invalid_argument("not square");
    if (x < 1) throw std::invalid_argument("bad power");
    Matrix result = Matrix::identity(A.rows());
    Matrix base = A;
    while (x > 0) {
        if (x % 2 == 1) result = multiply(result, base);
        x /= 2;
        if (x > 0) base = multiply(base, base);
    }
    return result;
}
