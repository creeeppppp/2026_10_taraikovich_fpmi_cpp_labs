#include "oop_complex.h"

Complex::Complex(double real_val, double img_val) {
    real = real_val;
    img = img_val;
}
Complex::Complex(const Complex& other) {
    if (this != &other) {
        this->real = other.real;
        this->img = other.img;
    }
}
Complex& Complex::operator=(const Complex& other) {
    if (this != &other) {
        this->real = other.real;
        this->img = other.img;
    }
    return *this;
}
bool Complex::operator==(const Complex& other) const {
    if ((this->real == other.real) && (this->img == other.img)) {
        return true;
    } else {
        return false;
    }
}
bool Complex::operator!=(const Complex& other) const {
    if ((this->real == other.real) && (this->img == other.img)) {
        return false;
    } else {
        return true;
    }
}
Complex Complex::operator+() const {
    return Complex(real, img);
}
Complex Complex::operator-() const {
    return Complex(-real, -img);
}
Complex& Complex::operator+=(const Complex& rhs) {
    this->real += rhs.real;
    this->img += rhs.img;
    return *this;
}
Complex& Complex::operator+=(const double& rhs) {
    this->real += rhs;
    return *this;
}
Complex& Complex::operator-=(const Complex& rhs) {
    this->real -= rhs.real;
    this->img -= rhs.img;
    return *this;
}
Complex& Complex::operator-=(const double& rhs) {
    this->real -= rhs;
    return *this;
}
Complex& Complex::operator*=(const Complex& rhs) {
    double new_real = (this->real * rhs.real) + (this->img * (-1) * rhs.img);
    double new_img = (this->img * rhs.real) + (this->real * rhs.img);
    this->real = new_real;
    this->img = new_img;
    return *this;
}
Complex& Complex::operator*=(const double& rhs) {
    this->real *= rhs;
    this->img *= rhs;
    return *this;
}
Complex& Complex::operator/=(const Complex& rhs) {
    double denom = (rhs.real * rhs.real) + (rhs.img * rhs.img);
    double new_real = ((this->real * rhs.real) + ((-1) * this->img * -rhs.img)) / denom;
    double new_img = ((this->img * rhs.real) + (this->real * -rhs.img)) / denom;
    this->real = new_real;
    this->img = new_img;
    return *this;
}
Complex& Complex::operator/=(const double& rhs) {
    this->real /= rhs;
    this->img /= rhs;
    return *this;
}

Complex operator+(const Complex& lhs, const Complex& rhs) {
    Complex temp(lhs);
    temp += rhs;
    return temp;
}
Complex operator+(const double& lhs, const Complex& rhs) {
    Complex temp(rhs);
    temp += lhs;
    return temp;
}
Complex operator+(const Complex& lhs, const double& rhs) {
    Complex temp(lhs);
    temp += rhs;
    return temp;
}

Complex operator-(const Complex& lhs, const Complex& rhs) {
    Complex temp(lhs);
    temp -= rhs;
    return temp;
}
Complex operator-(const double& lhs, const Complex& rhs) {
    return Complex(lhs, 0.0) - rhs;
}
Complex operator-(const Complex& lhs, const double& rhs) {
    Complex temp(lhs);
    temp -= rhs;
    return temp;
}

Complex operator*(const Complex& lhs, const Complex& rhs) {
    Complex temp(lhs);
    temp *= rhs;
    return temp;
}
Complex operator*(const double& lhs, const Complex& rhs) {
    Complex temp(rhs);
    temp *= lhs;
    return temp;
}
Complex operator*(const Complex& lhs, const double& rhs) {
    Complex temp(lhs);
    temp *= rhs;
    return temp;
}

Complex operator/(const Complex& lhs, const Complex& rhs) {
    Complex temp(lhs);
    temp /= rhs;
    return temp;
}
Complex operator/(const double& lhs, const Complex& rhs) {
    return Complex(lhs, 0.0) / rhs;
}
Complex operator/(const Complex& lhs, const double& rhs) {
    Complex temp(lhs);
    temp /= rhs;
    return temp;
}

double Complex::Real() const {
    return this->real;
}
double Complex::Imag() const {
    return this->img;
}

void Complex::Real(double real_val) {
    this->real = real_val;
}
void Complex::Imag(double img_val) {
    this->img = img_val;
}

double Complex::Abs() const {
    return std::sqrt((this->real * this->real) + (this->img * this->img));
}

std::ostream& operator<<(std::ostream& os, const Complex& z) {
    os << z.Real();
    if (z.Imag() >= 0) {
        os << "+" << z.Imag() << 'i';
    } else {
        os << z.Imag() << 'i';
    }
    return os;
}

std::istream& operator>>(std::istream& is, Complex& z) {
    double real = 0.0;
    double img = 0.0;
    if (is >> real >> img) {
        z.Real(real);
        z.Imag(img);
    }
    return is;
}
