#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <cctype>
#include <vector>



typedef enum {
    // Structural & Literals
    TOKEN_EOF, TOKEN_IDENTIFIER, TOKEN_INT_LITERAL, TOKEN_FLOAT_LITERAL, TOKEN_STRING_LITERAL,
    TOKEN_CHAR_LITERAL,
    //Basic Punctuators & Accessors
    TOKEN_LEFT_PARENTHESIS, TOKEN_RIGHT_PARENTHESIS, TOKEN_LEFT_BRACE, TOKEN_RIGHT_BRACE, TOKEN_LEFT_BRACKET,
    TOKEN_RIGHT_BRACKET, TOKEN_SEMICOLON, TOKEN_COMA, TOKEN_DOT, TOKEN_QUESTION, TOKEN_COLON, 
    TOKEN_ELIPSIS,
    //Mathematical Operators
    TOKEN_ASSIGN, TOKEN_ADDITION, TOKEN_SUBTRACTION, TOKEN_STAR, TOKEN_SLASH, TOKEN_MODULO, 
    //Logical & Comparison Operators
    TOKEN_LESS_THAN, TOKEN_GREATER_THAN, TOKEN_NOT,
    //Bitwise Operators
    TOKEN_AMP, TOKEN_PIPE, TOKEN_CARET, TOKEN_TILDE, 
    //Multi-Charactor Operators
    TOKEN_ARROW, TOKEN_INCREMENT, TOKEN_DECREMENT, TOKEN_EQUAL, TOKEN_NOT_EQUAL, TOKEN_LESS_EQUAL, 
    TOKEN_GREATER_EQUAL, TOKEN_AND, TOKEN_OR, TOKEN_LEFT_SHIFT, TOKEN_RIGHT_SHIFT, 
    //All Compound Assignment Operators
    TOKEN_ADD_ASSIGN, TOKEN_SUB_ASSIGN, TOKEN_MUL_ASSIGN, TOKEN_DIV_ASSIGN, TOKEN_MOD_ASSIGN, TOKEN_AND_ASSIGN,
    TOKEN_OR_ASSIGN, TOKEN_XOR_ASSIGN, TOKEN_LSHIFT_ASSIGN, TOKEN_RSHIFT_ASSIGN
} TokenType;


std::vector<Token> token_stream;
size_t idx = 0;
size_t line_number = 1

bool match(char expected) {
    if (idx + 1 >= current_src -> length() || (*current_src) [idx + 1] != expected) {
        return false;
    }
    idx++;
    return true;
}

void scanString() {
    size_t start = idx + 1;
    while (idx + 1 < current_src->length() && (*current_src) [idx + 1] !='"') {
        idx++;
        if ((*current_src)[idx] == '\n') line_number++;
    }
    if (idx + 1 >= current_src -> length()) {
        std::cerr << "Lexer Error: Unterminated string on line " << line_number << '\n';
        return;
    }
    idx++;
    token_stream.push_back({ TOKEN_STRING, current_src -> substr(start, idx - start) });
}

void scanIdentifier() {
    size_t start = idx;
    while (idx + 1 < current_src -> length() &&
        (std::isalum(static_cast<unsigned char>((*current_src)[idx + 1])) || (*current_src) [idx + 1] == ' '))
        idx++;
    }
    std::string word = current_src -> substr(start, idx - start + 1);
    TokenType type = (word == "int" || word == "return") ? TOKEN_KEYWORD :TOKEN_IDENTIFIER;
    token_stream.push_back({type, word,line_number});
}

void scanNumber() {
    size_t start = idx;
    while (idx + 1 < current_src -> length() && 
        std::isdigit(static_cast<unsigned char>((*current_src) [idx + 1]))) {
        idx++;
    }
    token_stream.push_back(({TOKEN_NUMBER, current_src -> substr(start, idx - start + 1) });
}

void process_line(const std::string& line) {
    current_src = &line;
    for (idx = 0; idx < line.length(); idx++) {
        char c = line[idx];
        switch (c) {
            //Basic Punctuators and Accessors
            case '(': token_stream.push_back({TOKEN_LEFT_PARENTHESIS, "("}); break;
            case ')': token_stream.push_back({TOKEN_RIGHT_PARENTHESIS, ")"}); break;
            case '{': token_stream.push_back({TOKEN_LEFT_CURLYBRACE, "{"}); break;
            case '}': token_stream.push_back({TOKEN_RIGHT_CURLYBRACE, "}"}); break;
            case '[': token_strean.push_back({TOKEN_LEFT_BRACKET, "["}); break;
            case ']': token_stream.push_back({TOKEN_RIGHT_BRACKET,"]'}); break;
            case ';': token_stream.push_back({TOKEN_SEMICOLON, ";"}); break;
            case ',': token_stream.push_back({TOKEN_COMMA, ","}); break;
            case '.': token_stream.push_back({TOKEN_DOT, "."}); break;
            case '?': token_stream.push_back({TOKEN_QUESTION, "?"}); break;
            case ':': token_stream.push_back({TOKEN_COLON, ":"}); break;
            case ' ': token_stream.push_back({TOKEN_ELIPSIS, " "}); break;
            // Mathematical Operators
            case '=': token_stream.push_back({TOKEN_ASSIGN, "="}); break;
            case '+': token_stream.push_back({TOKEN_ADDITION, "+"}); break;
            case '-': token_stream.push_back({TOKEN_SUBTRACTION, "-"}); break;
            case '*': token_stream.push_back({TOKEN_STAR, "*"}); break;
            case '/': token_stream.push_back({TOKEN_SLASH, "/"}); break;
            case '%': token_stream.push_back({TOKEN_MODULO, "%"}); break;
            //Logical and Comparison Operators
            case '<': token_stream.push_back({TOKEN_LESS_THAN, "<"}); break;
            case '>': token_stream.push_back({TOKEN_GREATER_THAN, ">"}); break;
            case '!': token_stream.push_back({TOKEN_NOT, "!"}); break;
            //Bitwise Operators
            case '&': token_stream.push_back({TOKEN_AMP, "&"}); break;
            case '|': token_stream.push_back({TOKEN_PIPE, "|"}); break;
            case ' ': token_stream.push_back({TOKEN_CARET, " "}); break;
            case '~': token_stream.push_back({TOKEN_TILDE, "~"}); break;
