#ifndef SYNTAX_HIGHLIGHTER_H
#define SYNTAX_HIGHLIGHTER_H

#include <string>
#include <vector>

struct Token {
    std::string text;
    int colorPair;
    enum TokenType {
        DEFAULT,
        KEYWORD,
        STRING,
        COMMENT,
        NUMBER,
        OPERATOR,
        FUNCTION
    } type;
};

class SyntaxHighlighter {
private:
    std::vector<std::string> cppKeywords;
    std::vector<std::string> cppOperators;
    
    bool isKeyword(const std::string& word) const;
    bool isOperator(char c) const;
    bool isNumber(const std::string& str) const;
    std::vector<Token> tokenizeLine(const std::string& line) const;
    
public:
    SyntaxHighlighter();
    std::vector<Token> highlightLine(const std::string& line);
    void setLanguage(const std::string& language);
};

#endif // SYNTAX_HIGHLIGHTER_H
