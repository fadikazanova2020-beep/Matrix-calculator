// Student 6 test
#include "inverse.h"
#include "test_utils.h"
int main() {
    Matrix A = Matrix::parse("[1 2;3 4]");
    check("inverse 2x2", inverse(A).toString(), "[-2 1;1.5 -0.5]");
    check("inverse complex", inverse(Matrix::parse("[i 0;0 2]")).toString(), "[-i 0;0 0.5]");
    check("needs swap", inverse(Matrix::parse("[0 1;1 0]")).toString(), "[0 1;1 0]");
    check("divide", divide(Matrix::parse("[2 4;6 8]"), Matrix::parse("[2 0;0 2]")).toString(), "[1 2;3 4]");
    checkError("singular", [] { inverse(Matrix::parse("[1 2;2 4]")); });
    checkError("singular 3x3", [] { inverse(Matrix::parse("[1 2 3;4 5 6;7 8 9]")); });
    checkError("non square", [] { inverse(Matrix::parse("[1 2 3]")); });
    return failures;
}
