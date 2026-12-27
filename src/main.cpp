// Student 4 - main program
// Input:  line 1 = matrix, line 2 = operator, line 3 = second matrix or power
#include <iostream>
#include <stdexcept>
#include <string>
#include "Matrix.h"
#include "arithmetic.h"
#include "power_transpose.h"
#include "determinant.h"
#include "inverse.h"

static std::string readLine() {
    std::string line;
    if (!std::getline(std::cin, line)) throw std::invalid_argument("missing input");
    return line;
}

static std::string checkedText(const Matrix& R) {    // no inf / nan in output
    for (int r = 0; r < R.rows(); ++r)
        for (int c = 0; c < R.cols(); ++c)
            if (!R.get(r, c).isFinite()) throw std::overflow_error("overflow");
    return R.toString();
}

static std::string run() {
    Matrix A = Matrix::parse(readLine());
    std::string op = trim(readLine());

    if (op == "+") return checkedText(add(A, Matrix::parse(readLine())));
    if (op == "-") return checkedText(subtract(A, Matrix::parse(readLine())));
    if (op == "*") return checkedText(multiply(A, Matrix::parse(readLine())));
    if (op == "/") return checkedText(divide(A, Matrix::parse(readLine())));
    if (op == "^") return checkedText(power(A, parsePower(readLine())));
    if (op == "T") return checkedText(transpose(A));
    if (op == "I") return checkedText(inverse(A));
    if (op == "D") {
        Complex d = determinant(A);
        if (!d.isFinite()) throw std::overflow_error("overflow");
        return d.toString();
    }
    throw std::invalid_argument("unknown operator");
}

int main() {
    try {
        std::cout << run() << std::endl;
    } catch (const std::exception&) {
        std::cout << "ERROR" << std::endl;
    }
    return 0;
}
