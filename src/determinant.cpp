// Student 5 - determinant (Gaussian elimination with partial pivoting)
#include "determinant.h"
#include <cfloat>
#include <stdexcept>
#include <utility>
#include <vector>

Complex determinant(const Matrix& A) {
    if (!A.isSquare()) throw std::invalid_argument("not square");
    int n = A.rows();
    std::vector<std::vector<Complex> > a(n, std::vector<Complex>(n));
    // mag = size of the numbers that built each cell, used to detect rounding noise
    std::vector<std::vector<float> > mag(n, std::vector<float>(n));
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c) {
            a[r][c] = A.get(r, c);
            mag[r][c] = a[r][c].magnitude();
        }

    Complex det(1.0f);
    for (int k = 0; k < n; ++k) {
        int p = k;                                   // row with the largest pivot
        for (int r = k + 1; r < n; ++r)
            if (a[r][k].magnitude() > a[p][k].magnitude()) p = r;
        if (a[p][k].isZero()) return Complex(0.0f);
        if (p != k) {
            std::swap(a[p], a[k]);
            std::swap(mag[p], mag[k]);
            det = det * Complex(-1.0f);              // each swap flips the sign
        }
        det = det * a[k][k];
        for (int r = k + 1; r < n; ++r) {
            Complex f = a[r][k] / a[k][k];
            for (int c = k + 1; c < n; ++c) {
                Complex t = f * a[k][c];
                a[r][c] = a[r][c] - t;
                mag[r][c] += t.magnitude();
                if (a[r][c].magnitude() <= n * FLT_EPSILON * mag[r][c])
                    a[r][c] = Complex(0.0f);         // it is really zero
            }
        }
    }
    return det;
}
