#include "SyntaxHighlighter.h"
#include <algorithm>
#include <cctype>

SyntaxHighlighter::SyntaxHighlighter() {
    // C++ keywords
    cppKeywords = {
        "int", "float", "double", "char", "bool", "void", "auto", "const", "static",
        "class", "struct", "union", "enum", "namespace", "using", "typedef",
        "public", "private", "protected", "virtual", "override", "final",
        "if", "else", "switch", "case", "default", "for", "while", "do", "break", "continue",
        "return", "goto", "try", "catch", "throw", "noexcept",
        "template", "typename", "concept", "requires", "constexpr", "consteval", "constinit",
        "nullptr", "true", "false", "and", "or", "not", "xor", "bitand", "bitor", "compl",
        "new", "delete", "this", "sizeof", "alignof", "typeid", "decltype",
        "include", "define", "ifdef", "ifndef", "endif", "elif"
    };
    
    // C++ operators
    cppOperators = {
        "+", "-", "*", "/", "%", "++", "--",
        "==", "!=", ">", "<", ">=", "<=",
        "&&", "||", "!", "&", "|", "^", "~",
        "<<", ">>", "=", "+=", "-=", "*=", "/=", "%=",
        "&=", "|=", "^=", "<<=", ">>=",
        "->", ".*", "->*", "::", "?", ":"
    };
}

bool SyntaxHighlighter::isKeyword(const std::string& word) const {
    return std::find(cppKeywords.begin(), cppKeywords.end(), word) != cppKeywords.end();
}

bool SyntaxHighlighter::isOperator(char c) const {
    return std::string("+-*/%=<>!&|^~?:.").find(c) != std::string::npos;
}

bool SyntaxHighlighter::isNumber(const std::string& str) const {
    if (str.empty()) return false;
    
    size_t i = 0;
    // Handle hex prefix
    if (str.length() > 2 && str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        i = 2;
        while (i < str.length()) {
            if (!std::isxdigit(str[i])) return false;
            i++;
        }
        return true;
    }
    
    // Handle binary prefix
    if (str.length() > 2 && str[0] == '0' && (str[1] == 'b' || str[1] == 'B')) {
        i = 2;
        while (i < str.length()) {
            if (str[i] != '0' && str[i] != '1') return false;
            i++;
        }
        return true;
    }
    
    // Handle decimal numbers
    bool hasDecimal = false;
    for (; i < str.length(); i++) {
        if (str[i] == '.') {
            if (hasDecimal) return false;
            hasDecimal = true;
        } else if (!std::isdigit(str[i])) {
            break;
        }
    }
    
    // Handle suffixes
    if (i < str.length()) {
        std::string suffix = str.substr(i);
        std::transform(suffix.begin(), suffix.end(), suffix.begin(), ::tolower);
        if (suffix == "l" || suffix == "ul" || suffix == "ll" || suffix == "ull" ||
            suffix == "f" || suffix == "d" || suffix == "u") {
            return true;
        }
        return false;
    }
    
    return true;
}

std::vector<Token> SyntaxHighlighter::tokenizeLine(const std::string& line) const {
    std::vector<Token> tokens;
    size_t i = 0;
    
    while (i < line.length()) {
        // Skip whitespace
        if (std::isspace(line[i])) {
            i++;
            continue;
        }
        
        // Handle comments
        if (i + 1 < line.length()) {
            if (line[i] == '/' && line[i + 1] == '/') {
                Token token;
                token.text = line.substr(i);
                token.type = Token::COMMENT;
                token.colorPair = 4; // Cyan for comments
                tokens.push_back(token);
                break;
            }
            if (line[i] == '/' && line[i + 1] == '*') {
                // Multi-line comment start
                Token token;
                token.text = line.substr(i);
                token.type = Token::COMMENT;
                token.colorPair = 4;
                tokens.push_back(token);
                break;
            }
        }
        
        // Handle strings
        if (line[i] == '"' || line[i] == '\'') {
            char quote = line[i];
            size_t start = i;
            i++;
            
            while (i < line.length() && line[i] != quote) {
                if (line[i] == '\\' && i + 1 < line.length()) {
                    i += 2; // Skip escaped character
                } else {
                    i++;
                }
            }
            
            if (i < line.length()) {
                i++; // Include closing quote
            }
            
            Token token;
            token.text = line.substr(start, i - start);
            token.type = Token::STRING;
            token.colorPair = 3; // Green for strings
            tokens.push_back(token);
            continue;
        }
        
        // Handle numbers
        if (std::isdigit(line[i]) || (line[i] == '.' && i + 1 < line.length() && std::isdigit(line[i + 1]))) {
            size_t start = i;
            
            while (i < line.length() && (std::isdigit(line[i]) || line[i] == '.' || 
                   (line[i] >= 'a' && line[i] <= 'f') || (line[i] >= 'A' && line[i] <= 'F') ||
                   line[i] == 'x' || line[i] == 'X' || line[i] == 'b' || line[i] == 'B')) {
                i++;
            }
            
            // Handle suffixes
            while (i < line.length() && std::tolower(line[i]) >= 'a' && std::tolower(line[i]) <= 'z') {
                i++;
            }
            
            Token token;
            token.text = line.substr(start, i - start);
            token.type = Token::NUMBER;
            token.colorPair = 5; // Yellow for numbers
            tokens.push_back(token);
            continue;
        }
        
        // Handle identifiers and keywords
        if (std::isalpha(line[i]) || line[i] == '_') {
            size_t start = i;
            while (i < line.length() && (std::isalnum(line[i]) || line[i] == '_')) {
                i++;
            }
            
            std::string word = line.substr(start, i - start);
            Token token;
            token.text = word;
            
            if (isKeyword(word)) {
                token.type = Token::KEYWORD;
                token.colorPair = 2; // Blue for keywords
            } else if (i < line.length() && line[i] == '(') {
                token.type = Token::FUNCTION;
                token.colorPair = 6; // Magenta for functions
            } else {
                token.type = Token::DEFAULT;
                token.colorPair = 1; // White for identifiers
            }
            
            tokens.push_back(token);
            continue;
        }
        
        // Handle operators
        if (isOperator(line[i])) {
            size_t start = i;
            while (i < line.length() && isOperator(line[i])) {
                i++;
            }
            
            Token token;
            token.text = line.substr(start, i - start);
            token.type = Token::OPERATOR;
            token.colorPair = 6; // Magenta for operators
            tokens.push_back(token);
            continue;
        }
        
        // Handle everything else as default
        Token token;
        token.text = line.substr(i, 1);
        token.type = Token::DEFAULT;
        token.colorPair = 1;
        tokens.push_back(token);
        i++;
    }
    
    return tokens;
}

std::vector<Token> SyntaxHighlighter::highlightLine(const std::string& line) {
    return tokenizeLine(line);
}

void SyntaxHighlighter::setLanguage(const std::string& language) {
    // For now, only C++ is supported
    // Could be extended to support other languages
}
