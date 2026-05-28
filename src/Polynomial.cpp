#include "Polynomial.h"
#include "Deg.h"
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <cmath>
#include <ostream>
#include <sstream>

namespace {
bool monomDegGreater(const Monom& a, const Monom& b) {
    return degRevLexGreater(a.deg, b.deg);
}
}

Polynomial::Polynomial() {}

void Polynomial::insertSortedMonom(ForwardList<Monom>& list, const Monom& m) {
    if (m.isZero()) return;
    if (list.empty()) {
        list.push_front(m);
        return;
    }
    if (degRevLexGreater(m.deg, list.front().deg)) {
        list.push_front(m);
        return;
    }
    if (!degRevLexLess(m.deg, list.front().deg) && !degRevLexLess(list.front().deg, m.deg)) {
        list.front().coeff += m.coeff;
        if (list.front().isZero()) list.pop_front();
        return;
    }
    auto prev = list.begin();
    auto next = list.begin();
    ++next;
    while (next != list.end() && degRevLexLess(m.deg, (*next).deg)) {
        prev = next;
        ++next;
    }
    if (next != list.end() && !degRevLexLess((*next).deg, m.deg) && !degRevLexLess(m.deg, (*next).deg)) {
        (*next).coeff += m.coeff;
        if ((*next).isZero()) list.erase_after(prev);
    } else {
        list.insert_after(prev, m);
    }
}

void Polynomial::appendMonom(ForwardList<Monom>& list, const Monom& m) {
    if (m.isZero()) return;
    if (list.empty()) {
        list.push_front(m);
        return;
    }
    auto prev = list.begin();
    auto it = list.begin();
    ++it;
    while (it != list.end()) {
        prev = it;
        ++it;
    }
    list.insert_after(prev, m);
}

void Polynomial::addMonom(double coeff, unsigned int deg) {
    if (coeff == 0.0) return;
    insertSortedMonom(terms, Monom(coeff, deg));
}

void Polynomial::mergeAdd(const ForwardList<Monom>& a, const ForwardList<Monom>& b, ForwardList<Monom>& result, double signB) {
    result.clear();
    auto pa = a.begin();
    auto pb = b.begin();
    while (pa != a.end() && pb != b.end()) {
        if (degRevLexGreater((*pa).deg, (*pb).deg)) {
            appendMonom(result, *pa);
            ++pa;
        } else if (degRevLexLess((*pa).deg, (*pb).deg)) {
            appendMonom(result, Monom((*pb).coeff * signB, (*pb).deg));
            ++pb;
        } else {
            double c = (*pa).coeff + (*pb).coeff * signB;
            if (c != 0.0) appendMonom(result, Monom(c, (*pa).deg));
            ++pa;
            ++pb;
        }
    }
    while (pa != a.end()) {
        appendMonom(result, *pa);
        ++pa;
    }
    while (pb != b.end()) {
        appendMonom(result, Monom((*pb).coeff * signB, (*pb).deg));
        ++pb;
    }
}

Polynomial Polynomial::operator+(const Polynomial& other) const {
    Polynomial r;
    mergeAdd(terms, other.terms, r.terms, 1.0);
    return r;
}

Polynomial Polynomial::operator-(const Polynomial& other) const {
    Polynomial r;
    mergeAdd(terms, other.terms, r.terms, -1.0);
    return r;
}

Polynomial Polynomial::operator*(const Polynomial& other) const {
    std::vector<Monom> products;
    for (auto pa = terms.begin(); pa != terms.end(); ++pa) {
        for (auto pb = other.terms.begin(); pb != other.terms.end(); ++pb) {
            double c = (*pa).coeff * (*pb).coeff;
            if (c != 0.0) {
                products.push_back(Monom(c, degAdd((*pa).deg, (*pb).deg)));
            }
        }
    }
    std::sort(products.begin(), products.end(), monomDegGreater);
    Polynomial r;
    size_t i = 0;
    while (i < products.size()) {
        double c = products[i].coeff;
        unsigned int d = products[i].deg;
        while (i + 1 < products.size() && !degRevLexLess(products[i + 1].deg, d) && !degRevLexLess(d, products[i + 1].deg)) {
            i++;
            c += products[i].coeff;
        }
        if (c != 0.0) {
            insertSortedMonom(r.terms, Monom(c, d));
        }
        i++;
    }
    return r;
}

Polynomial Polynomial::operator*(double c) const {
    if (c == 0.0) return Polynomial();
    Polynomial r;
    for (auto it = terms.begin(); it != terms.end(); ++it) {
        insertSortedMonom(r.terms, Monom((*it).coeff * c, (*it).deg));
    }
    return r;
}

Polynomial Polynomial::operator/(double c) const {
    if (c == 0.0) throw std::runtime_error("division by zero");
    Polynomial r;
    for (auto it = terms.begin(); it != terms.end(); ++it) {
        insertSortedMonom(r.terms, Monom((*it).coeff / c, (*it).deg));
    }
    return r;
}

Polynomial Polynomial::multByMonom(double c, unsigned int d) const {
    if (c == 0.0) return Polynomial();
    Polynomial r;
    for (auto it = terms.begin(); it != terms.end(); ++it) {
        insertSortedMonom(r.terms, Monom((*it).coeff * c, degAdd((*it).deg, d)));
    }
    return r;
}

double Polynomial::evaluate(double x) const {
    double sum = 0.0;
    for (auto it = terms.begin(); it != terms.end(); ++it) {
        sum += (*it).coeff * std::pow(x, static_cast<double>((*it).deg));
    }
    return sum;
}

double Polynomial::evaluate(const double* values) const {
    double sum = 0.0;
    unsigned int exps[MAX_VARS];
    for (auto it = terms.begin(); it != terms.end(); ++it) {
        decodeDeg((*it).deg, exps);
        double term = (*it).coeff;
        for (int i = 0; i < MAX_VARS; i++) {
            if (exps[i] > 0) term *= std::pow(values[i], static_cast<double>(exps[i]));
        }
        sum += term;
    }
    return sum;
}

namespace {
std::string polyToString(const Polynomial& p) {
    std::ostringstream os;
    p.print(os);
    return os.str();
}
std::string padRight(const std::string& s, size_t w) {
    if (s.size() >= w) return s;
    return s + std::string(w - s.size(), ' ');
}
}

bool Polynomial::divide(const Polynomial& divisor, Polynomial& quotient, Polynomial& remainder, std::ostream* schemeOut) const {
    if (divisor.terms.empty()) return false;
    quotient.getTerms().clear();
    remainder = *this;
    const Monom& leadDivM = divisor.terms.front();
    if (leadDivM.coeff == 0.0) return false;

    std::vector<std::string> leftLines;
    const size_t LEFT_WIDTH = 24;

    if (schemeOut) {
        leftLines.push_back(polyToString(remainder));
        leftLines.push_back("");
    }

    while (!remainder.terms.empty()) {
        const Monom& leadRemM = remainder.terms.front();
        if (!degCanDivide(leadRemM.deg, leadDivM.deg)) break;
        unsigned int qd;
        if (!degSub(leadRemM.deg, leadDivM.deg, &qd)) break;
        double qc = leadRemM.coeff / leadDivM.coeff;
        quotient.addMonom(qc, qd);
        Polynomial toSub = divisor.multByMonom(qc, qd);

        if (schemeOut) {
            leftLines.push_back("- ( " + polyToString(toSub) + " )");
            leftLines.push_back("---------------");
        }

        remainder = remainder - toSub;

        if (schemeOut) {
            leftLines.push_back(polyToString(remainder));
        }
    }

    if (schemeOut) {
        std::string divStr = polyToString(divisor);
        std::string quotStr = polyToString(quotient);
        std::string remStr = polyToString(remainder);
        *schemeOut << padRight(leftLines[0], LEFT_WIDTH) << "  |  " << divStr << std::endl;
        *schemeOut << padRight(leftLines[1], LEFT_WIDTH) << "  |  " << quotStr << std::endl;
        for (size_t i = 2; i < leftLines.size(); i++) {
            *schemeOut << padRight(leftLines[i], LEFT_WIDTH) << std::endl;
        }
    }
    return true;
}

void Polynomial::print(std::ostream& out) const {
    static const char VAR_NAMES[] = "xyztuvwpqr";
    bool first = true;
    unsigned int exps[MAX_VARS];
    for (auto it = terms.begin(); it != terms.end(); ++it) {
        const Monom& m = *it;
        if (!first && m.coeff >= 0) out << "+";
        first = false;
        decodeDeg(m.deg, exps);
        if (m.deg == 0) {
            out << m.coeff;
        } else {
            if (m.coeff != 1.0 && m.coeff != -1.0) out << m.coeff << "*";
            if (m.coeff == -1.0) out << "-";
            bool needMul = false;
            for (int i = 0; i < MAX_VARS; i++) {
                if (exps[i] == 0) continue;
                if (needMul) out << "*";
                needMul = true;
                out << VAR_NAMES[i];
                if (exps[i] > 1) out << "^" << exps[i];
            }
        }
    }
    if (first) out << "0";
}
