// Student 1 - Complex class
#include "Complex.h"
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <sstream>
#include <stdexcept>

Complex::Complex(float real, float imag) : re(real), im(imag) {}
float Complex::real() const { return re; }
float Complex::imag() const { return im; }
float Complex::magnitude() const { return std::hypot(re, im); }
bool Complex::isZero() const { return re == 0.0f && im == 0.0f; }
bool Complex::isFinite() const { return std::isfinite(re) && std::isfinite(im); }

Complex Complex::operator+(const Complex& o) const { return Complex(re + o.re, im + o.im); }
Complex Complex::operator-(const Complex& o) const { return Complex(re - o.re, im - o.im); }

Complex Complex::operator*(const Complex& o) const {
    // (a+bi)(c+di) = (ac-bd) + (ad+bc)i
    return Complex(re * o.re - im * o.im, re * o.im + im * o.re);
}

Complex Complex::operator/(const Complex& o) const {
    if (o.isZero()) throw std::runtime_error("divide by zero");
    // Smith's method: avoids overflow when squaring big numbers
    if (std::fabs(o.re) >= std::fabs(o.im)) {
        float r = o.im / o.re;
        float d = o.re + o.im * r;
        return Complex((re + im * r) / d, (im - re * r) / d);
    }
    float r = o.re / o.im;
    float d = o.re * r + o.im;
    return Complex((re * r + im) / d, (im * r - re) / d);
}

static std::string formatFloat(float x) {
    if (x == 0.0f) x = 0.0f;              // turns -0 into 0
    std::ostringstream out;
    out.precision(6);
    out << x;
    return out.str();
}

std::string Complex::toString() const {
    if (im == 0.0f) return formatFloat(re);
    std::string imagText;
    if (im == 1.0f) imagText = "i";
    else if (im == -1.0f) imagText = "-i";
    else imagText = formatFloat(im) + "i";
    if (re == 0.0f) return imagText;
    if (im > 0.0f) return formatFloat(re) + "+" + imagText;
    return formatFloat(re) + imagText;    // imagText already starts with '-'
}

static bool isDigit(char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; }

// Reads an unsigned number (12, 2.5, .5, 5., 1e3) starting at pos.
// Returns false (and keeps pos) if there is no number there.
static bool readNumber(const std::string& s, size_t& pos, float& value) {
    size_t p = pos;
    size_t digits = 0;
    while (p < s.size() && isDigit(s[p])) { ++p; ++digits; }
    if (p < s.size() && s[p] == '.') {
        ++p;
        while (p < s.size() && isDigit(s[p])) { ++p; ++digits; }
    }
    if (digits == 0) return false;
    if (p < s.size() && (s[p] == 'e' || s[p] == 'E')) {
        size_t q = p + 1;
        if (q < s.size() && (s[q] == '+' || s[q] == '-')) ++q;
        if (q >= s.size() || !isDigit(s[q])) throw std::invalid_argument("bad exponent");
        while (q < s.size() && isDigit(s[q])) ++q;
        p = q;
    }
    value = std::strtof(s.substr(pos, p - pos).c_str(), nullptr);
    if (!std::isfinite(value)) throw std::invalid_argument("number too big");
    pos = p;
    return true;
}

// Accepted forms: a   bi   a+bi   a-bi   i   -i   a+i
Complex Complex::parse(const std::string& s) {
    float realPart = 0.0f, imagPart = 0.0f;
    bool haveReal = false, haveImag = false;
    size_t pos = 0;
    if (s.empty()) throw std::invalid_argument("empty number");

    while (pos < s.size()) {
        float sign = 1.0f;
        if (s[pos] == '+' || s[pos] == '-') {
            sign = (s[pos] == '-') ? -1.0f : 1.0f;
            ++pos;
        } else if (pos != 0) {
            throw std::invalid_argument("missing sign");
        }
        float value = 1.0f;
        bool hasNumber = readNumber(s, pos, value);
        if (pos < s.size() && s[pos] == 'i') {
            ++pos;
            imagPart = sign * value;
            haveImag = true;
            if (pos != s.size()) throw std::invalid_argument("text after i");
        } else {
            if (!hasNumber || haveReal || haveImag) throw std::invalid_argument("bad number");
            realPart = sign * value;
            haveReal = true;
        }
    }
    return Complex(realPart, imagPart);
}
