#pragma once
#include "abstract_decimal.h"
#include <ostream>
#include <stdexcept>

class Fraction : public Decimal {
public:
    Fraction();
    Fraction(int numer, int denom);
    Fraction(const Fraction& other);
    Fraction(Fraction&& other);
    ~Fraction();

    Fraction& operator=(const Fraction& other);
    Fraction& operator=(Fraction&& other);

    friend Fraction operator+(const Fraction& a, const Fraction& b);
    friend Fraction operator*(const Fraction& a, const Fraction& b);
    friend std::ostream& operator<<(std::ostream& os, const Fraction& f);

    double convertToDecimal() const override;

private:
    int* numer_;
    int* denom_;
};
