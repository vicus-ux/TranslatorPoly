#ifndef POLYTOKEN_H
#define POLYTOKEN_H

#include <string>

enum class PolyTokenType {
    NUMBER,
    VAR,
    PLUS,
    MINUS,
    MUL,
    DIV,
    CARET,
    LPAREN,
    RPAREN,
    ASSIGN,
    ID,
    END,
    UNKNOWN
};

struct PolyToken {
    PolyTokenType type;
    std::string value;
    int position;

    PolyToken() : type(PolyTokenType::UNKNOWN), value(""), position(0) {}
    PolyToken(PolyTokenType t, const std::string& v, int p) : type(t), value(v), position(p) {}
};

#endif
