// Student 3 test
#include "arithmetic.h"
#include "test_utils.h"
int main() {
    Matrix A = Matrix::parse("[1 2;3 4]"), B = Matrix::parse("[5 6;7 8]");
    check("A+B", add(A, B).toString(), "[6 8;10 12]");
    check("A-B", subtract(A, B).toString(), "[-4 -4;-4 -4]");
    check("A*B", multiply(A, B).toString(), "[19 22;43 50]");
    check("complex *", multiply(Matrix::parse("[i]"), Matrix::parse("[i]")).toString(), "[-1]");
    checkError("add wrong size", [&] { add(A, Matrix::parse("[1 2 3]")); });
    checkError("multiply wrong size", [&] { multiply(A, Matrix::parse("[1 2 3]")); });
    return failures;
}
