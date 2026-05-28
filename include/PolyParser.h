#ifndef POLYPARSER_H
#define POLYPARSER_H

#include "PolyToken.h"
#include "Polynomial.h"
#include <map>
#include <string>

struct FactorResult {
    bool isMonom;
    double coeff;
    unsigned int deg;
    Polynomial poly;
};

class PolyParser {
public:
    PolyParser(const PolyToken* tokens, int tokenCount);

    bool parse(Polynomial& result, std::string& error);
    bool parseAssignment(std::string& varName, Polynomial& result, std::string& error);

    void setPolyVars(std::map<std::string, Polynomial>* vars) { polyVars = vars; }

private:
    const PolyToken* tokens;
    int tokenCount;
    int pos;
    static const int MAX_DEG = 10;
    std::map<std::string, Polynomial>* polyVars;

    const PolyToken* current() const;
    bool atEnd() const;
    void advance();
    bool check(PolyTokenType t) const;

    bool parseExpr(Polynomial& result, std::string& error);
    bool parseTerm(Polynomial& result, std::string& error);
    bool parseFactor(FactorResult& fr, std::string& error);
};

#endif
