#ifndef POLYLEXER_H
#define POLYLEXER_H

#include "PolyToken.h"
#include "Polynomial.h"
#include <string>
#include <map>

class PolyLexer {
public:
    PolyLexer(const std::string& str = "");

    void setInput(const std::string& str);
    PolyToken getNextToken();

    void getAllTokens(PolyToken* tokens, int& count, int maxTokens);

    std::map<std::string, Polynomial>& getPolyVars() { return polyVars; }
    const std::map<std::string, Polynomial>& getPolyVars() const { return polyVars; }
    void setPoly(const std::string& name, const Polynomial& p);
    bool getPoly(const std::string& name, Polynomial& p) const;

private:
    std::string input;
    size_t pos;
    std::map<std::string, Polynomial> polyVars;

    void skipWhitespace();
    char peek() const;
    char advance();
};

#endif
