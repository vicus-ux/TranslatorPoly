#include "PolyLexer.h"
#include "PolyParser.h"
#include "Polynomial.h"
#include "Deg.h"
#include <iostream>
#include <string>
#include <sstream>

const int MAX_POLY_TOKENS = 256;

static bool isAssignment(const PolyToken* tokens, int count) {
    for (int i = 0; i < count; i++) {
        if (tokens[i].type == PolyTokenType::ASSIGN) return true;
    }
    return false;
}

static void printPolyTokens(const PolyToken* tokens, int count) {
    for (int i = 0; i < count; i++) {
        const PolyToken& t = tokens[i];
        if (t.type == PolyTokenType::END) break;
        std::cout << "[" << t.value << "] ";
    }
    std::cout << std::endl;
}

int main() {
    PolyLexer lexer;
    std::string input;

    std::cout << "=== Polynomial translator (n variables, n < 10) ===" << std::endl;
    std::cout << "Variables: x, y, z, t, u, v, w, p, q, r" << std::endl;
    std::cout << "Examples: x^2+y*z, P = x*y+1, P-Q (subtraction), eval P 1 2 0.5 (x=1,y=2,z=0.5)" << std::endl;
    std::cout << "Commands: vars, clear, eval P [values], div P Q, exit" << std::endl;

    while (true) {
        std::cout << "\n>>> ";
        std::getline(std::cin, input);
        size_t start = input.find_first_not_of(" \t");
        if (start == std::string::npos) continue;
        size_t end = input.find_last_not_of(" \t");
        input = input.substr(start, end - start + 1);

        if (input == "exit" || input == "quit") {
            std::cout << "Bye." << std::endl;
            break;
        }
        if (input == "vars") {
            const auto& vars = lexer.getPolyVars();
            if (vars.empty()) std::cout << "No polynomials defined." << std::endl;
            else {
                for (const auto& kv : vars) {
                    std::cout << kv.first << " = ";
                    kv.second.print(std::cout);
                    std::cout << std::endl;
                }
            }
            continue;
        }
        if (input == "clear") {
            lexer.getPolyVars().clear();
            std::cout << "Cleared." << std::endl;
            continue;
        }

        if (input.size() >= 5 && input.substr(0, 5) == "eval ") {
            std::string rest = input.substr(5);
            size_t start = rest.find_first_not_of(" \t");
            if (start == std::string::npos) {
                std::cout << "Usage: eval P [x y z ...]" << std::endl;
                continue;
            }
            rest = rest.substr(start);
            size_t sp = rest.find_first_of(" \t");
            std::string name = (sp != std::string::npos) ? rest.substr(0, sp) : rest;
            if (name.empty()) {
                std::cout << "Usage: eval P [x y z ...]" << std::endl;
                continue;
            }
            Polynomial p;
            if (!lexer.getPoly(name, p)) {
                std::cout << "Unknown polynomial: " << name << std::endl;
                continue;
            }
            double values[MAX_VARS] = {0};
            int numValues = 0;
            if (sp != std::string::npos) {
                std::string numPart = rest.substr(sp + 1);
                size_t numStart = numPart.find_first_not_of(" \t");
                if (numStart != std::string::npos) {
                    std::istringstream iss(numPart.substr(numStart));
                    for (int i = 0; i < MAX_VARS; i++) {
                        if (!(iss >> values[i])) break;
                        numValues = i + 1;
                    }
                }
            }
            std::cout << name << "(";
            for (int i = 0; i < numValues; i++) {
                if (i > 0) std::cout << ", ";
                std::cout << values[i];
            }
            std::cout << ") = " << p.evaluate(values) << std::endl;
            continue;
        }

        if (input.size() >= 4 && input.substr(0, 4) == "div ") {
            std::string rest = input.substr(4);
            size_t sp = rest.find(' ');
            std::string nameA = rest.substr(0, sp);
            std::string nameB = (sp != std::string::npos) ? rest.substr(sp + 1) : "";
            Polynomial a, b;
            if (!lexer.getPoly(nameA, a) || !lexer.getPoly(nameB, b)) {
                std::cout << "Usage: div P Q" << std::endl;
                continue;
            }
            Polynomial quot, rem;
            if (!a.divide(b, quot, rem, &std::cout)) {
                std::cout << "Division by zero or invalid divisor." << std::endl;
                continue;
            }
            continue;
        }

        lexer.setInput(input);
        PolyToken tokens[MAX_POLY_TOKENS];
        int tokenCount = 0;
        lexer.getAllTokens(tokens, tokenCount, MAX_POLY_TOKENS);

        for (int i = 0; i < tokenCount; i++) {
            if (tokens[i].type == PolyTokenType::UNKNOWN) {
                std::cout << "Lexer error: unknown symbol at position " << tokens[i].position << std::endl;
                break;
            }
        }

        printPolyTokens(tokens, tokenCount);

        PolyParser parser(tokens, tokenCount);
        parser.setPolyVars(&lexer.getPolyVars());

        if (isAssignment(tokens, tokenCount)) {
            std::string varName;
            Polynomial poly;
            std::string error;
            if (!parser.parseAssignment(varName, poly, error)) {
                std::cout << "Parse error: " << error << std::endl;
                continue;
            }
            lexer.setPoly(varName, poly);
            std::cout << varName << " = ";
            poly.print(std::cout);
            std::cout << std::endl;
        } else {
            Polynomial poly;
            std::string error;
            if (!parser.parse(poly, error)) {
                std::cout << "Parse error: " << error << std::endl;
                continue;
            }
            std::cout << "Result: ";
            poly.print(std::cout);
            std::cout << std::endl;
        }
    }
    return 0;
}
