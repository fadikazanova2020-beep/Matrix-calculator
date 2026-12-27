// Student 4 test (transpose and power)
#include "power_transpose.h"
#include "test_utils.h"
int main() {
    Matrix A = Matrix::parse("[1 2;3 4]");
    check("transpose 2x2", transpose(A).toString(), "[1 3;2 4]");
    check("transpose 2x3", transpose(Matrix::parse("[1 2 3;4 5 i]")).toString(), "[1 4;2 5;3 i]");
    check("A^1", power(A, 1).toString(), "[1 2;3 4]");
    check("A^3", power(A, 3).toString(), "[37 54;81 118]");
    checkError("power 0", [] { parsePower("0"); });
    checkError("power -2", [] { parsePower("-2"); });
    checkError("power 2.5", [] { parsePower("2.5"); });
    checkError("non square", [] { power(Matrix::parse("[1 2 3]"), 2); });
    return failures;
}
