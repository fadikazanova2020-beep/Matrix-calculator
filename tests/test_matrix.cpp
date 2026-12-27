// Student 2 test
#include "Matrix.h"
#include "test_utils.h"
int main() {
    check("read and print", Matrix::parse("[10 2.13 3;-5 0 4;16.5 1 8]").toString(),
          "[10 2.13 3;-5 0 4;16.5 1 8]");
    check("complex values", Matrix::parse("[1+2i -i;3 4i]").toString(), "[1+2i -i;3 4i]");
    checkError("missing bracket", [] { Matrix::parse("[1 2;3 4"); });
    checkError("uneven rows", [] { Matrix::parse("[1 2;3]"); });
    checkError("strange char", [] { Matrix::parse("[1 a;3 4]"); });
    checkError("empty matrix", [] { Matrix::parse("[]"); });
    checkError("trailing ;", [] { Matrix::parse("[1 2;]"); });
    return failures;
}
