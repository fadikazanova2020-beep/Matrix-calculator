// Student 2 - Matrix class, input parsing and output format
#include "Matrix.h"
#include <sstream>
#include <stdexcept>

Matrix::Matrix(int rows, int cols) : nRows(rows), nCols(cols) {
    if (rows < 1 || cols < 1 || rows > MAX_SIZE || cols > MAX_SIZE)
        throw std::invalid_argument("bad size");
    data.assign(static_cast<size_t>(rows) * cols, Complex());
}

int Matrix::rows() const { return nRows; }
int Matrix::cols() const { return nCols; }
bool Matrix::isSquare() const { return nRows == nCols; }
Complex Matrix::get(int r, int c) const { return data.at(r * nCols + c); }
void Matrix::set(int r, int c, const Complex& value) { data.at(r * nCols + c) = value; }

Matrix Matrix::identity(int n) {
    Matrix I(n, n);
    for (int i = 0; i < n; ++i) I.set(i, i, Complex(1.0f));
    return I;
}

std::string Matrix::toString() const {
    std::string out = "[";
    for (int r = 0; r < nRows; ++r) {
        if (r > 0) out += ";";
        for (int c = 0; c < nCols; ++c) {
            if (c > 0) out += " ";
            out += get(r, c).toString();
        }
    }
    return out + "]";
}

std::string trim(const std::string& s) {
    const char* spaces = " \t\r\n";
    size_t first = s.find_first_not_of(spaces);
    if (first == std::string::npos) return "";
    size_t last = s.find_last_not_of(spaces);
    return s.substr(first, last - first + 1);
}

Matrix Matrix::parse(const std::string& text) {
    std::string s = trim(text);
    if (s.size() < 2 || s.front() != '[' || s.back() != ']')
        throw std::invalid_argument("missing brackets");
    std::string body = s.substr(1, s.size() - 2);

    std::vector<std::vector<Complex> > values;
    size_t start = 0;
    while (true) {
        size_t end = body.find(';', start);
        std::string rowText = body.substr(start, end == std::string::npos ? std::string::npos : end - start);
        std::istringstream words(rowText);
        std::string word;
        std::vector<Complex> row;
        while (words >> word) {
            row.push_back(Complex::parse(word));   // rejects strange characters
            if (row.size() > MAX_SIZE) throw std::invalid_argument("too many columns");
        }
        if (row.empty()) throw std::invalid_argument("empty row");
        if (!values.empty() && row.size() != values[0].size())
            throw std::invalid_argument("rows have different lengths");
        values.push_back(row);
        if (values.size() > MAX_SIZE) throw std::invalid_argument("too many rows");
        if (end == std::string::npos) break;
        start = end + 1;
    }

    Matrix m(static_cast<int>(values.size()), static_cast<int>(values[0].size()));
    for (int r = 0; r < m.rows(); ++r)
        for (int c = 0; c < m.cols(); ++c)
            m.set(r, c, values[r][c]);
    return m;
}
