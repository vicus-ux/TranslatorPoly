#ifndef MONOM_H
#define MONOM_H

struct Monom {
    double coeff;
    unsigned int deg;

    Monom() : coeff(0), deg(0) {}
    Monom(double c, unsigned int d) : coeff(c), deg(d) {}

    bool isZero() const { return coeff == 0.0; }
};

#endif
