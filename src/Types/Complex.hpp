#pragma once
#include <cmath>
#include <ostream>
#include <stdexcept>

class Complex {
public:
    double re;
    double im;

    Complex() : re(0.0), im(0.0) {}
    Complex(double re, double im = 0.0) : re(re), im(im) {}


    Complex operator+(const Complex& o) const { return {re + o.re, im + o.im}; }
    Complex operator-(const Complex& o) const { return {re - o.re, im - o.im}; }

    Complex operator*(const Complex& o) const {
        return {re * o.re - im * o.im,
                re * o.im + im * o.re};
    }

    Complex operator/(const Complex& o) const {
        double denom = o.re * o.re + o.im * o.im;
        if (denom == 0.0) throw std::runtime_error("Division by zero");
        return {(re * o.re + im * o.im) / denom,
                (im * o.re - re * o.im) / denom};
    }

    Complex& operator+=(const Complex& o) { *this = *this + o; return *this; }
    Complex& operator-=(const Complex& o) { *this = *this - o; return *this; }
    Complex& operator*=(const Complex& o) { *this = *this * o; return *this; }
    Complex& operator/=(const Complex& o) { *this = *this / o; return *this; }

    Complex operator-() const { return {-re, -im}; }

    bool operator==(const Complex& o) const { return re == o.re && im == o.im; }
    bool operator!=(const Complex& o) const { return !(*this == o); }


    double abs()      const { return std::sqrt(re * re + im * im); }
    double arg()      const { return std::atan2(im, re); }
    Complex conj()    const { return {re, -im}; }
    double normSq()   const { return re * re + im * im; }

   

    std::string toString() const {
    if (re == 0.0 && im == 0.0) return "0";
    if (re == 0.0) return std::format("{}i", im);
    if (im == 0.0) return std::format("{}", re);
    char sign = std::signbit(im) ? '-' : '+';
    return std::format("{}{}{}i", re, sign, std::abs(im));
}
};


inline double abs(const Complex& c) { return c.abs(); }