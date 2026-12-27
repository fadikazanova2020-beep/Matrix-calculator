// Student 6 - inverse (Gauss-Jordan) and divide
#include "inverse.h"
#include "arithmetic.h"
#include <cfloat>
#include <stdexcept>
#include <utility>
#include <vector>

Matrix inverse(const Matrix& A) {
    if (!A.isSquare()) throw std::invalid_argument("not square");
    int n = A.rows();
    int w = 2 * n;                                   // augmented matrix [A | I]
    std::vector<std::vector<Complex> > a(n, std::vector<Complex>(w));
    std::vector<std::vector<float> > mag(n, std::vector<float>(w, 0.0f));
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) a[r][c] = A.get(r, c);
        a[r][n + r] = Complex(1.0f);
        for (int c = 0; c < w; ++c) mag[r][c] = a[r][c].magnitude();
    }

    for (int k = 0; k < n; ++k) {
        int p = k;
        for (int r = k + 1; r < n; ++r)
            if (a[r][k].magnitude() > a[p][k].magnitude()) p = r;
        if (a[p][k].isZero()) throw std::runtime_error("singular matrix");
        std::swap(a[p], a[k]);
        std::swap(mag[p], mag[k]);

        Complex pivot = a[k][k];
        for (int c = 0; c < w; ++c) {
            a[k][c] = a[k][c] / pivot;
            mag[k][c] /= pivot.magnitude();
        }
        for (int r = 0; r < n; ++r) {
            if (r == k || a[r][k].isZero()) continue;
            Complex f = a[r][k];
            for (int c = 0; c < w; ++c) {
                Complex t = f * a[k][c];
                a[r][c] = a[r][c] - t;
                mag[r][c] += t.magnitude();
                if (a[r][c].magnitude() <= n * FLT_EPSILON * mag[r][c])
                    a[r][c] = Complex(0.0f);
            }
        }
    }

    Matrix R(n, n);                                  // right half is A^-1
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c) R.set(r, c, a[r][n + c]);
    return R;
}

Matrix divide(const Matrix& A, const Matrix& B) {
    if (!B.isSquare() || A.cols() != B.rows()) throw std::invalid_argument("size mismatch");
    return multiply(A, inverse(B));
}
