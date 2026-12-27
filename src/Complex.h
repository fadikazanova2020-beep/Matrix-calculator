// Student 1 - Complex class
#ifndef COMPLEX_H
#define COMPLEX_H
#include <string>

class Complex {
private:
    float re;   // real part
    float im;   // imaginary part
public:
    Complex(float real = 0.0f, float imag = 0.0f);
    float real() const;
    float imag() const;
    float magnitude() const;              // |z|
    bool isZero() const;
    bool isFinite() const;                // false if inf or nan
    Complex operator+(const Complex& o) const;
    Complex operator-(const Complex& o) const;
    Complex operator*(const Complex& o) const;
    Complex operator/(const Complex& o) const;  // throws on divide by zero
    std::string toString() const;         // "3+2i", "-i", "5"
    static Complex parse(const std::string& s); // throws on bad text
};
#endif
