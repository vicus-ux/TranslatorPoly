#include "Deg.h"

void decodeDeg(unsigned int deg, unsigned int* exponents) {
    for (int i = 0; i < MAX_VARS; i++) {
        exponents[i] = deg % 10;
        deg /= 10;
    }
}

unsigned int encodeDeg(const unsigned int* exponents) {
    unsigned int d = 0;
    unsigned int base = 1;
    for (int i = 0; i < MAX_VARS; i++) {
        unsigned int e = exponents[i];
        if (e > 9) e = 9;
        d += e * base;
        base *= 10;
    }
    return d;
}

unsigned int singleVarDeg(int varIndex, unsigned int exp) {
    if (varIndex < 0 || varIndex >= MAX_VARS || exp > 9) return 0;
    unsigned int e[MAX_VARS] = {0};
    e[varIndex] = exp;
    return encodeDeg(e);
}

bool degLexLess(unsigned int a, unsigned int b) {
    unsigned int ea[MAX_VARS], eb[MAX_VARS];
    decodeDeg(a, ea);
    decodeDeg(b, eb);
    for (int i = 0; i < MAX_VARS; i++) {
        if (ea[i] != eb[i]) return ea[i] < eb[i];
    }
    return false;
}

bool degLexGreater(unsigned int a, unsigned int b) {
    return degLexLess(b, a);
}

bool degRevLexLess(unsigned int a, unsigned int b) {
    unsigned int ea[MAX_VARS], eb[MAX_VARS];
    decodeDeg(a, ea);
    decodeDeg(b, eb);
    for (int i = MAX_VARS - 1; i >= 0; i--) {
        if (ea[i] != eb[i]) return ea[i] < eb[i];
    }
    return false;
}

bool degRevLexGreater(unsigned int a, unsigned int b) {
    return degRevLexLess(b, a);
}

unsigned int degAdd(unsigned int a, unsigned int b) {
    unsigned int ea[MAX_VARS], eb[MAX_VARS];
    decodeDeg(a, ea);
    decodeDeg(b, eb);
    for (int i = 0; i < MAX_VARS; i++) {
        ea[i] += eb[i];
        if (ea[i] > 9) ea[i] = 9;
    }
    return encodeDeg(ea);
}

bool degSub(unsigned int a, unsigned int b, unsigned int* out) {
    unsigned int ea[MAX_VARS], eb[MAX_VARS];
    decodeDeg(a, ea);
    decodeDeg(b, eb);
    for (int i = 0; i < MAX_VARS; i++) {
        if (ea[i] < eb[i]) return false;
        ea[i] -= eb[i];
    }
    *out = encodeDeg(ea);
    return true;
}

bool degCanDivide(unsigned int a, unsigned int b) {
    unsigned int dummy;
    return degSub(a, b, &dummy);
}
