#pragma once
#include <cmath>
#include <iostream>
class Complex {
private:
    double real_;
    double imag_;
public:
    Complex(double real = 0.0, double imag = 0.0);
    Complex(const Complex& other);
    Complex& operator=(const Complex& other);
    double Real() const;
    double Imag() const;

    void Real(double real);
    void Imag(double imag);

    double Abs() const;
    Complex operator+() const;
    Complex operator-() const;

    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);
};

Complex operator+(const Complex& lhs, const Complex& rhs);
Complex operator-(const Complex& lhs, const Complex& rhs);
Complex operator*(const Complex& lhs, const Complex& rhs);
Complex operator/(const Complex& lhs, const Complex& rhs);

bool operator==(const Complex& lhs, const Complex& rhs);
bool operator!=(const Complex& lhs, const Complex& rhs);

std::ostream& operator<<(std::ostream& os, const Complex& c);
std::istream& operator>>(std::istream& is, Complex& c);