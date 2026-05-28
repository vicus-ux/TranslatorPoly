#include "PolyParser.h"
#include "Deg.h"
#include <cstdlib>
#include <cctype>
#include <cstring>

static int getVarIndex(const std::string& name) {
    if (name.size() != 1) return -1;
    static const char* vars = "xyztuvwpqr";
    const char* p = strchr(vars, name[0]);
    return p ? static_cast<int>(p - vars) : -1;
}

PolyParser::PolyParser(const PolyToken* tokens, int tokenCount)
    : tokens(tokens), tokenCount(tokenCount), pos(0), polyVars(nullptr) {}

const PolyToken* PolyParser::current() const {
    if (pos >= tokenCount) return nullptr;
    return &tokens[pos];
}

bool PolyParser::atEnd() const {
    return pos >= tokenCount || (current() && current()->type == PolyTokenType::END);
}

void PolyParser::advance() {
    if (pos < tokenCount) pos++;
}

bool PolyParser::check(PolyTokenType t) const {
    const PolyToken* c = current();
    return c && c->type == t;
}

bool PolyParser::parse(Polynomial& result, std::string& error) {
    result.getTerms().clear();
    pos = 0;
    return parseExpr(result, error);
}

bool PolyParser::parseAssignment(std::string& varName, Polynomial& poly, std::string& error) {
    if (tokenCount < 3 || !current() || current()->type != PolyTokenType::ID) {
        error = "Expected: ID = expression";
        return false;
    }
    varName = current()->value;
    advance();
    if (!check(PolyTokenType::ASSIGN)) {
        error = "Expected '=' after variable name";
        return false;
    }
    advance();
    return parseExpr(poly, error);
}

bool PolyParser::parseExpr(Polynomial& result, std::string& error) {
    double sign = 1.0;
    if (check(PolyTokenType::PLUS)) advance();
    else if (check(PolyTokenType::MINUS)) { sign = -1.0; advance(); }

    Polynomial term;
    if (!parseTerm(term, error)) return false;
    result = term * sign;

    while (check(PolyTokenType::PLUS) || check(PolyTokenType::MINUS)) {
        double opSign = check(PolyTokenType::PLUS) ? 1.0 : -1.0;
        advance();
        if (!parseTerm(term, error)) return false;
        result = result + (term * opSign);
    }
    return true;
}

bool PolyParser::parseTerm(Polynomial& result, std::string& error) {
    FactorResult fr;
    if (!parseFactor(fr, error)) return false;

    if (fr.isMonom) {
        result.getTerms().clear();
        result.addMonom(fr.coeff, fr.deg);
    } else {
        result = fr.poly;
    }

    while (check(PolyTokenType::MUL) || check(PolyTokenType::DIV)) {
        bool isMul = check(PolyTokenType::MUL);
        advance();
        if (!parseFactor(fr, error)) return false;

        if (fr.isMonom) {
            if (isMul) {
                result = result.multByMonom(fr.coeff, fr.deg);
            } else {
                if (fr.deg != 0 || fr.coeff == 0.0) {
                    error = "Division only by nonzero constant";
                    return false;
                }
                result = result / fr.coeff;
            }
        } else {
            if (!isMul) {
                error = "Division only by constant";
                return false;
            }
            result = result * fr.poly;
        }
    }
    return true;
}

bool PolyParser::parseFactor(FactorResult& fr, std::string& error) {
    fr.isMonom = true;
    fr.coeff = 1.0;
    fr.deg = 0;

    if (check(PolyTokenType::NUMBER)) {
        fr.coeff = std::atof(current()->value.c_str());
        advance();
        return true;
    }

    if (check(PolyTokenType::VAR)) {
        std::string varName = current()->value;
        int varIndex = getVarIndex(varName);
        if (varIndex < 0) {
            error = "Unknown variable: " + varName;
            return false;
        }
        advance();
        unsigned int exp = 1;
        if (check(PolyTokenType::CARET)) {
            advance();
            if (!check(PolyTokenType::NUMBER)) {
                error = "Expected number after ^";
                return false;
            }
            const std::string& v = current()->value;
            char* end = nullptr;
            long d = std::strtol(v.c_str(), &end, 10);
            if (end != v.c_str() + v.size() || d < 0 || d > MAX_DEG) {
                error = "Degree must be integer 0..10";
                return false;
            }
            exp = static_cast<unsigned int>(d);
            advance();
        }
        fr.coeff = 1.0;
        fr.deg = singleVarDeg(varIndex, exp);
        return true;
    }

    if (check(PolyTokenType::ID)) {
        std::string name = current()->value;
        advance();
        if (!polyVars) {
            error = "Unknown variable: " + name;
            return false;
        }
        auto it = polyVars->find(name);
        if (it == polyVars->end()) {
            error = "Unknown polynomial: " + name;
            return false;
        }
        fr.isMonom = false;
        fr.poly = it->second;
        return true;
    }

    if (check(PolyTokenType::LPAREN)) {
        advance();
        fr.isMonom = false;
        if (!parseExpr(fr.poly, error)) return false;
        if (!check(PolyTokenType::RPAREN)) {
            error = "Expected ')'";
            return false;
        }
        advance();
        return true;
    }

    if (check(PolyTokenType::MINUS)) {
        advance();
        if (!parseFactor(fr, error)) return false;
        if (fr.isMonom) fr.coeff = -fr.coeff;
        else fr.poly = fr.poly * (-1.0);
        return true;
    }

    error = "Unexpected token";
    return false;
}
