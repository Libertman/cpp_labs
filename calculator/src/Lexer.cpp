#include "Lexer.h"
#include <cctype>
#include <sstream>

namespace calc {

Lexer::Lexer(const PluginManager* pluginManager)
    : pluginManager_(pluginManager) {}

std::string Lexer::normalizeUnicode(const std::string& input) {
    std::string result;
    result.reserve(input.size());

    for (size_t i = 0; i < input.size(); ) {
        unsigned char c = static_cast<unsigned char>(input[i]);

        // Нормализация UTF-8 тире (–, —, −) в обычный минус
        if (c == 0xE2 && i + 2 < input.size()) {
            unsigned char c1 = static_cast<unsigned char>(input[i + 1]);
            unsigned char c2 = static_cast<unsigned char>(input[i + 2]);
            if ((c1 == 0x80 && (c2 == 0x93 || c2 == 0x94)) || (c1 == 0x88 && c2 == 0x92)) {
                result += '-';
                i += 3;
                continue;
            }
        }

        result += input[i];
        ++i;
    }

    return result;
}

void Lexer::skipWhitespace(const std::string& input, size_t& i) {
    while (i < input.size() && std::isspace(static_cast<unsigned char>(input[i]))) {
        ++i;
    }
}

Token Lexer::readNumber(const std::string& input, size_t& i) {
    const size_t tokenStart = i;
    const size_t n = input.size();
    size_t start = i;
    bool hasDot = false;

    while (i < n && (std::isdigit(static_cast<unsigned char>(input[i])) || input[i] == '.')) {
        if (input[i] == '.') {
            if (hasDot) break;
            hasDot = true;
        }
        ++i;
    }

    if (i < n && (input[i] == 'e' || input[i] == 'E')) {
        size_t expStart = i;
        ++i;
        if (i < n && (input[i] == '+' || input[i] == '-')) {
            ++i;
        }
        if (i < n && std::isdigit(static_cast<unsigned char>(input[i]))) {
            while (i < n && std::isdigit(static_cast<unsigned char>(input[i]))) {
                ++i;
            }
        } else {
            i = expStart;
        }
    }

    std::string numStr = input.substr(start, i - start);
    try {
        size_t idx = 0;
        double val = std::stod(numStr, &idx);
        return Token(TokenType::NUMBER, numStr, val, tokenStart);
    } catch (...) {
        throw LexerException("Invalid number format: '" + numStr + "'", tokenStart);
    }
}

Token Lexer::readIdentifier(const std::string& input, size_t& i) {
    const size_t tokenStart = i;
    const size_t n = input.size();
    size_t start = i;

    while (i < n && (std::isalnum(static_cast<unsigned char>(input[i])) || input[i] == '_')) {
        ++i;
    }

    std::string ident = input.substr(start, i - start);
    return Token(TokenType::IDENTIFIER, ident, tokenStart);
}

Token Lexer::readPunctuationOrOperator(const std::string& input, size_t& i) const {
    const size_t tokenStart = i;
    char c = input[i++];

    switch (c) {
        case '+': return Token(TokenType::PLUS, "+", tokenStart);
        case '-': return Token(TokenType::MINUS, "-", tokenStart);
        case '*': return Token(TokenType::MULTIPLY, "*", tokenStart);
        case '/': return Token(TokenType::DIVIDE, "/", tokenStart);
        case '(': return Token(TokenType::LPAREN, "(", tokenStart);
        case ')': return Token(TokenType::RPAREN, ")", tokenStart);
        case ',': return Token(TokenType::COMMA, ",", tokenStart);
        case '^': return Token(TokenType::CUSTOM_OP, "^", tokenStart);
        default: {
            std::string singleChar(1, c);
            if (pluginManager_ && pluginManager_->isBinaryOperator(singleChar)) {
                return Token(TokenType::CUSTOM_OP, singleChar, tokenStart);
            }
            throw LexerException("Unexpected character: '" + singleChar + "'", tokenStart);
        }
    }
}

std::vector<Token> Lexer::tokenize(const std::string& rawInput) {
    std::string input = normalizeUnicode(rawInput);
    std::vector<Token> tokens;
    size_t i = 0;
    const size_t n = input.size();

    while (i < n) {
        skipWhitespace(input, i);
        if (i >= n) {
            break;
        }

        char c = input[i];

        if (std::isdigit(static_cast<unsigned char>(c)) || (c == '.' && i + 1 < n && std::isdigit(static_cast<unsigned char>(input[i + 1])))) {
            tokens.push_back(readNumber(input, i));
        } else if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
            tokens.push_back(readIdentifier(input, i));
        } else {
            tokens.push_back(readPunctuationOrOperator(input, i));
        }
    }

    tokens.emplace_back(TokenType::END_OF_INPUT, "", n);
    return tokens;
}

} // namespace calc
