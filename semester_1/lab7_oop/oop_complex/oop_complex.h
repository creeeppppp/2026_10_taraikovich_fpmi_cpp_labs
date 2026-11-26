#pragma once
#include <iostream>
#include <cmath>

class Complex {
private:
    double real;
    double img;

public:
    Complex(double real_val = 0.0, double img_val = 0.0);
    Complex(const Complex& other);

    Complex& operator=(const Complex& other);
    bool operator==(const Complex& other) const;
    bool operator!=(const Complex& other) const;

    Complex operator+() const;
    Complex operator-() const;

    Complex& operator+=(const Complex& rhs);
    Complex& operator+=(const double& rhs);

    Complex& operator-=(const Complex& rhs);
    Complex& operator-=(const double& rhs);

    Complex& operator*=(const Complex& rhs);
    Complex& operator*=(const double& rhs);

    Complex& operator/=(const Complex& rhs);
    Complex& operator/=(const double& rhs);

    double Real() const;
    double Imag() const;

    void Real(double real_val);
    void Imag(double img_val);

    double Abs() const;
};
Complex operator+(const Complex& lhs, const Complex& rhs);
Complex operator+(const double& lhs, const Complex& rhs);
Complex operator+(const Complex& lhs, const double& rhs);

Complex operator-(const Complex& lhs, const Complex& rhs);
Complex operator-(const double& lhs, const Complex& rhs);
Complex operator-(const Complex& lhs, const double& rhs);

Complex operator*(const Complex& lhs, const Complex& rhs);
Complex operator*(const double& lhs, const Complex& rhs);
Complex operator*(const Complex& lhs, const double& rhs);

Complex operator/(const Complex& lhs, const Complex& rhs);
Complex operator/(const double& lhs, const Complex& rhs);
Complex operator/(const Complex& lhs, const double& rhs);

std::ostream& operator<<(std::ostream& os, const Complex& z);
std::istream& operator>>(std::istream& is, const Complex& z);
