#pragma once

#include <string>
#include <vector>
#include "Token.h"
#include "PluginManager.h"
#include "Exceptions.h"

namespace calc {

class Lexer {
public:
    explicit Lexer(const PluginManager* pluginManager = nullptr);

    std::vector<Token> tokenize(const std::string& input);

private:
    static std::string normalizeUnicode(const std::string& input);
    static void skipWhitespace(const std::string& input, size_t& i);
    static Token readNumber(const std::string& input, size_t& i);
    static Token readIdentifier(const std::string& input, size_t& i);
    Token readPunctuationOrOperator(const std::string& input, size_t& i) const;

    const PluginManager* pluginManager_{nullptr};
};

} // namespace calc
