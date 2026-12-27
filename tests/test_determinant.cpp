// Student 5 test
#include "determinant.h"
#include "test_utils.h"
static std::string det(const std::string& m) { return determinant(Matrix::parse(m)).toString(); }
int main() {
    check("2x2", det("[1 2;3 4]"), "-2");
    check("3x3", det("[2 0 0;0 3 0;0 0 4]"), "24");
    check("singular", det("[1 2 3;4 5 6;7 8 9]"), "0");
    check("needs swap", det("[0 1;1 0]"), "-1");
    check("complex", det("[i 0;0 i]"), "-1");
    check("big and small", det("[1 100000000;0 1]"), "1");
    checkError("non square", [] { det("[1 2 3]"); });
    return failures;
}
