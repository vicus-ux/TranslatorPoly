#include "PolyLexer.h"
#include "Deg.h"
#include <cctype>
#include <cstring>

static bool isVariableName(const std::string& s) {
    if (s.size() != 1) return false;
    char c = s[0];
    return std::islower(static_cast<unsigned char>(c)) && strchr("xyztuvwpqr", c) != nullptr;
}

PolyLexer::PolyLexer(const std::string& str) : input(str), pos(0) {}

void PolyLexer::setInput(const std::string& str) {
    input = str;
    pos = 0;
}

void PolyLexer::skipWhitespace() {
    while (pos < input.length() && std::isspace(static_cast<unsigned char>(input[pos]))) {
        pos++;
    }
}

char PolyLexer::peek() const {
    return pos < input.length() ? input[pos] : '\0';
}

char PolyLexer::advance() {
    if (pos < input.length()) return input[pos++];
    return '\0';
}

PolyToken PolyLexer::getNextToken() {
    skipWhitespace();
    if (pos >= input.length()) {
        return PolyToken(PolyTokenType::END, "", static_cast<int>(pos));
    }
    int startPos = static_cast<int>(pos);
    char c = peek();

    if (std::isdigit(static_cast<unsigned char>(c)) || (c == '.' && pos + 1 < input.length() && std::isdigit(static_cast<unsigned char>(input[pos + 1])))) {
        std::string value;
        while (peek() && (std::isdigit(static_cast<unsigned char>(peek())) || peek() == '.')) {
            value += advance();
        }
        return PolyToken(PolyTokenType::NUMBER, value, startPos);
    }

    if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
        std::string value;
        while (peek() && (std::isalnum(static_cast<unsigned char>(peek())) || peek() == '_')) {
            value += advance();
        }
        if (isVariableName(value))
            return PolyToken(PolyTokenType::VAR, value, startPos);
        return PolyToken(PolyTokenType::ID, value, startPos);
    }

    if (c == '+') { advance(); return PolyToken(PolyTokenType::PLUS, "+", startPos); }
    if (c == '-') { advance(); return PolyToken(PolyTokenType::MINUS, "-", startPos); }
    if (c == '*') { advance(); return PolyToken(PolyTokenType::MUL, "*", startPos); }
    if (c == '/') { advance(); return PolyToken(PolyTokenType::DIV, "/", startPos); }
    if (c == '^') { advance(); return PolyToken(PolyTokenType::CARET, "^", startPos); }
    if (c == '(') { advance(); return PolyToken(PolyTokenType::LPAREN, "(", startPos); }
    if (c == ')') { advance(); return PolyToken(PolyTokenType::RPAREN, ")", startPos); }
    if (c == '=') { advance(); return PolyToken(PolyTokenType::ASSIGN, "=", startPos); }

    std::string unknown(1, advance());
    return PolyToken(PolyTokenType::UNKNOWN, unknown, startPos);
}

void PolyLexer::getAllTokens(PolyToken* tokens, int& count, int maxTokens) {
    count = 0;
    PolyToken tok;
    do {
        tok = getNextToken();
        if (count < maxTokens) tokens[count++] = tok;
    } while (tok.type != PolyTokenType::END && tok.type != PolyTokenType::UNKNOWN);
}

void PolyLexer::setPoly(const std::string& name, const Polynomial& p) {
    polyVars[name] = p;
}

bool PolyLexer::getPoly(const std::string& name, Polynomial& p) const {
    auto it = polyVars.find(name);
    if (it == polyVars.end()) return false;
    p = it->second;
    return true;
}
