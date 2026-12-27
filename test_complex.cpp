// Student 1 test
#include "Complex.h"
#include "test_utils.h"
int main() {
    Complex a = Complex::parse("3+2i"), b = Complex::parse("1-i");
    check("(3+2i)+(1-i)", (a + b).toString(), "4+i");
    check("(3+2i)-(1-i)", (a - b).toString(), "2+3i");
    check("(3+2i)*(1-i)", (a * b).toString(), "5-i");
    check("(3+2i)/(1-i)", (a / b).toString(), "0.5+2.5i");
    check("parse -i", Complex::parse("-i").toString(), "-i");
    check("parse 2.5i", Complex::parse("2.5i").toString(), "2.5i");
    checkError("parse abc", [] { Complex::parse("abc"); });
    checkError("parse 3++2i", [] { Complex::parse("3++2i"); });
    checkError("divide by zero", [] { Complex(1) / Complex(0); });
    return failures;
}
