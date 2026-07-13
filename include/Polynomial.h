#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include "ForwardList.h"
#include "Monom.h"
#include "Deg.h"
#include <ostream>

class Polynomial {
public:
    Polynomial();
    Polynomial(const Polynomial& other) = default;
    Polynomial& operator=(const Polynomial& other) = default;

    void addMonom(double coeff, unsigned int deg);

    Polynomial operator+(const Polynomial& other) const;
    Polynomial operator-(const Polynomial& other) const;

    Polynomial operator*(const Polynomial& other) const;

    Polynomial operator*(double c) const;
    Polynomial operator/(double c) const;

    Polynomial multByMonom(double c, unsigned int d) const;

    double evaluate(double x) const;
    double evaluate(const double* values) const;

    bool divide(const Polynomial& divisor, Polynomial& quotient, Polynomial& remainder, std::ostream* schemeOut = nullptr) const;

    const ForwardList<Monom>& getTerms() const { return terms; }
    ForwardList<Monom>& getTerms() { return terms; }

    void print(std::ostream& out) const;

private:
    ForwardList<Monom> terms;

    static void insertSortedMonom(ForwardList<Monom>& list, const Monom& m);
    static void appendMonom(ForwardList<Monom>& list, const Monom& m);
    static void mergeAdd(const ForwardList<Monom>& a, const ForwardList<Monom>& b, ForwardList<Monom>& result, double signB);
};

#endif
