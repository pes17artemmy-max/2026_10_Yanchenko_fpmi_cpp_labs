#include "oop_complex.h"
Complex::Complex(double real, double imag) : real_(real), imag_(imag) {}
Complex::Complex(const Complex& other) : real_(other.real_), imag_(other.imag_) {}
Complex& Complex::operator=(const Complex& other) {
    if (this != &other) {
        real_ = other.real_;
        imag_ = other.imag_;
    }
    return *this;
}
double Complex::Real() const {
    return real_;
}
double Complex::Imag() const {
    return imag_;
}
void Complex::Real(double real) {
    real_ = real;
}
void Complex::Imag(double imag) {
    imag_ = imag;
}
double Complex::Abs() const {
    return std::hypot(real_, imag_);
}
Complex Complex::operator+() const {
    return *this;
}
Complex Complex::operator-() const {
    return Complex(-real_, -imag_);
}
Complex& Complex::operator+=(const Complex& other) {
    real_ += other.real_;
    imag_ += other.imag_;
    return *this;
}
Complex& Complex::operator-=(const Complex& other) {
    real_ -= other.real_;
    imag_ -= other.imag_;
    return *this;
}
Complex& Complex::operator*=(const Complex& other) {
    double new_real = real_ * other.real_ - imag_ * other.imag_;
    double new_imag = real_ * other.imag_ + imag_ * other.real_;
    real_ = new_real;
    imag_ = new_imag;
    return *this;
}
Complex& Complex::operator/=(const Complex& other) {
    double denom = other.real_ * other.real_ + other.imag_ * other.imag_;
    double new_real = (real_ * other.real_ + imag_ * other.imag_) / denom;
    double new_imag = (imag_ * other.real_ - real_ * other.imag_) / denom;
    real_ = new_real;
    imag_ = new_imag;
    return *this;
}
Complex operator+(const Complex& lhs, const Complex& rhs) {
    Complex res = lhs;
    res += rhs;
    return res;
}
Complex operator-(const Complex& lhs, const Complex& rhs) {
    Complex res = lhs;
    res -= rhs;
    return res;
}
Complex operator*(const Complex& lhs, const Complex& rhs) {
    Complex res = lhs;
    res *= rhs;
    return res;
}
Complex operator/(const Complex& lhs, const Complex& rhs) {
    Complex res = lhs;
    res /= rhs;
    return res;
}
bool operator==(const Complex& lhs, const Complex& rhs) {
    return lhs.Real() == rhs.Real() && lhs.Imag() == rhs.Imag();
}
bool operator!=(const Complex& lhs, const Complex& rhs) {
    return !(lhs == rhs);
}
std::ostream& operator<<(std::ostream& os, const Complex& c) {
    os << c.Real();
    if (c.Imag() >= 0) {
        os << " + " << c.Imag() << "i";
    }
    else {
        os << " - " << -c.Imag() << "i";
    }
    return os;
}
std::istream& operator>>(std::istream& is, Complex& c) {
    double real = 0.0;
    double imag = 0.0;
    if (is >> real >> imag) {
        c = Complex(real, imag);
    }
    return is;
}