#ifndef DEG_H
#define DEG_H

const int MAX_VARS = 10;

void decodeDeg(unsigned int deg, unsigned int* exponents);

unsigned int encodeDeg(const unsigned int* exponents);

unsigned int singleVarDeg(int varIndex, unsigned int exp);

bool degLexLess(unsigned int a, unsigned int b);

bool degLexGreater(unsigned int a, unsigned int b);

bool degRevLexLess(unsigned int a, unsigned int b);

bool degRevLexGreater(unsigned int a, unsigned int b);

unsigned int degAdd(unsigned int a, unsigned int b);

bool degSub(unsigned int a, unsigned int b, unsigned int* out);

bool degCanDivide(unsigned int a, unsigned int b);

#endif
