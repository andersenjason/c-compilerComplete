#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <cctype>
#include <vector>
#include "Common.hpp"



typedef enum {
    // Structural & Literals
    TOKEN_EOF = 0, TOKEN_IDENTIFIER, TOKEN_INT_LITERAL, TOKEN_FLOAT_LITERAL, TOKEN_STRING_LITERAL, TOKEN_CHAR_LITERAL,
    
    // Keywords (C89/C90 Core 32)
    KEYWORD_AUTO, KEYWORD_BREAK, KEYWORD_CASE, KEYWORD_CHAR, KEYWORD_CONST, KEYWORD_CONTINUE, KEYWORD_DEFAULT, 
    KEYWORD_DO, KEYWORD_DOUBLE, KEYWORD_ELSE, KEYWORD_ENUM, KEYWORD_EXTERN, KEYWORD_FLOAT, KEYWORD_FOR, KEYWORD_GOTO, 
    KEYWORD_IF, KEYWORD_INT, KEYWORD_LONG, KEYWORD_REGISTER, KEYWORD_RETURN, KEYWORD_SHORT, KEYWORD_SIGNED, 
    KEYWORD_SIZEOF, KEYWORD_STATIC, KEYWORD_STRUCT, KEYWORD_SWITCH, KEYWORD_TYPEDEF, KEYWORD_UNION,
    KEYWORD_UNSIGNED, KEYWORD_VOID, KEYWORD_VOLATILE, KEYWORD_WHILE,               
    
    // Keywords (Modern Extensions: C99 / C11)
    KEYWORD_INLINE, KEYWORD_RESTRICT, KEYWORD_BOOL, KEYWORD_COMPLEX, KEYWORD_IMAGINARY, 
    KEYWORD_ATOMIC, KEYWORD_THREAD_LOCAL, KEYWORD_ALIGNAS, KEYWORD_ALIGNOF, KEYWORD_GENERIC, KEYWORD_STATIC_ASSERT,

    // Basic Punctuators & Accessors
    TOKEN_LEFT_PARENTHESIS, TOKEN_RIGHT_PARENTHESIS,     // ( )
    TOKEN_LEFT_CURLYBRACE, TOKEN_RIGHT_CURLYBRACE,     // { }
    TOKEN_LEFT_BRACKET, TOKEN_RIGHT_BRACKET,     // [ ]
    TOKEN_SEMICOLON, TOKEN_COMMA,   // ; ,
    TOKEN_DOT, TOKEN_ARROW,         // . ->
    TOKEN_QUESTION, TOKEN_COLON,    // ? :
    TOKEN_ELLIPSIS,               // ...

    // Mathematical Operators
    TOKEN_ASSIGN,                 // =
    TOKEN_ADDITION, TOKEN_SUBTRACTION,        // + -
    TOKEN_MULTIPLICATION, TOKEN_DIVISION,        // * /
    TOKEN_MODULO,                    // %
    TOKEN_INCREMENT, TOKEN_DECREMENT, // ++ --

    // Logical & Comparison Operators
    TOK_EQ, TOK_NEQ,            // == !=
    TOK_LT, TOK_GT,             // < >
    TOK_LTE, TOK_GTE,           // <= >=
    TOK_AND, TOK_OR, TOK_NOT,   // && || !

    // Bitwise Operators
    TOK_AMP, TOK_PIPE,          // & |
    TOK_CARET, TOK_TILDE,       // ^ ~
    TOK_LSHIFT, TOK_RSHIFT,     // << >>
    
    // All Compound Assignment Operators
    TOK_ADD_ASSIGN, TOK_SUB_ASSIGN, // += -=
    TOK_MUL_ASSIGN, TOK_DIV_ASSIGN, // *= /=
    TOK_MOD_ASSIGN,                 // %=
    TOK_AND_ASSIGN, TOK_OR_ASSIGN,  // &= |=
    TOK_XOR_ASSIGN,                 // ^=
    TOK_LSHIFT_ASSIGN, TOK_RSHIFT_ASSIGN // <<= >>=
} TokenType;




std::vector<Token> token_stream;
size_t line_number = 1;

const std::string* current_src = nullptr;
size_t idx = 0;

bool match(char expected) {
    if (idx + 1 >= current_src->length() || (*current_src)[idx + 1] != expected) {
        return false;
    }
    idx++;
    return true;
}

void scanString() {
    size_t start = idx + 1;
    while (idx + 1 < current_src->length() && (*current_src)[idx + 1] != '"') {
        idx++;
        if ((*current_src)[idx] == '\n') line_number++;
    }
    if (idx + 1 >= current_src->length()) {
        std::cerr << "Lexer Error: Unterminated string on line " << line_number << '\n';
        return;
    }
    idx++;
    token_stream.push_back({ TOKEN_STRING, current_src->substr(start, idx - start) });
}

void scanIdentifier() {
    size_t start = idx;
    while (idx + 1 < current_src->length() &&
           (std::isalnum(static_cast<unsigned char>((*current_src)[idx + 1])) || (*current_src)[idx + 1] == '_')) {
        idx++;
    }
    std::string word = current_src->substr(start, idx - start + 1);
    TokenType type = (word == "int" || word == "return") ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
    token_stream.push_back({ type, word, line_number });
}


void scanNumber() {
    size_t start = idx;
    while (idx + 1 < current_src->length() &&
           std::isdigit(static_cast<unsigned char>((*current_src)[idx + 1]))) {
        idx++;
    }
    token_stream.push_back({ TOKEN_NUMBER, current_src->substr(start, idx - start + 1) });
}

void process_line(const std::string& line) {
    current_src = &line;
    for (idx = 0; idx < line.length(); idx++) {
        char c = line[idx];
        switch (c) {
            case '(': token_stream.push_back({ TOKEN_LEFT_PARENTHESIS, "(" }); break;
            case ')': token_stream.push_back({ TOKEN_RIGHT_PARENTHESIS, ")" }); break;
            case '{': token_stream.push_back({ TOKEN_LEFT_CURLYBRACE, "{" });  break;
            case '}': token_stream.push_back({ TOKEN_RIGHT_CURLYBRACE, "}" }); break;
            case '[': token_stream.push_back({ TOKEN_LEFT_BRACKET, "[" });     break;
            case ']': token_stream.push_back({ TOKEN_RIGHT_BRACKET, "]" });     break;
            case ';': token_stream.push_back({ TOKEN_SEMICOLON, ";" });        break;
            case ',': token_stream.push_back({ TOKEN_COMA, "," });              break;
            case '.': token_stream.push_back({ TOKEN_DOT, "." });              break;
            case '?': token_stream.push_back({ TOKEN_QUESTION, "?" });          break;
            case ':': token_stream.push_back({ TOKEN_COLON, ":" });             break;

            case '!': token_stream.push_back(match('=') ? Token{TOKEN_NOT_EQUAL, "!="} :
                Token{TOKEN_NOT, "!"}); break;
            case '=': token_stream.push_back(match('=') ? Token{TOKEN_EQUALITY, "=="} :
                Token{TOKEN_ASSIGN_OP, "="}); break;
            case '*': token_stream.push_back(match('=') ? Token{TOKEN_MULTIPLY_ASSIGN, "*="} :
                Token{TOKEN_MULTIPLICATION, "*"}); break;
            case '%': token_stream.push_back(match('=') ? Token{TOKEN_MODULO_ASSIGN, "%="} :
                Token{TOKEN_MODULO, "%"}); break;
            case '/':
                if (match('/')) return;
                else if (match('=')) token_stream.push_back({TOKEN_DIVIDE_ASSIGN, "/="});
                else token_stream.push_back({TOKEN_DIVISION, "/"});
                break;

            case '+': if (match('+')) token_stream.push_back({TOKEN_INCREMENT, "++"});
                else if (match('=')) token_stream.push_back({TOKEN_INCREMENT_BY, "+="});
                else token_stream.push_back({TOKEN_ADDITION, "+"}); break;
            case '-': if (match('-')) token_stream.push_back({TOKEN_DECREMENT, "--"});
                else if (match('=')) token_stream.push_back({TOKEN_DECREMENT_BY, "-="});
                else if (match('>')) token_stream.push_back({TOKEN_ARROW, "->"});
                else token_stream.push_back({TOKEN_SUBTRACTION, "-"}); break;
            case '<': if (match('<')) token_stream.push_back({TOKEN_SHIFT_LEFT, "<<"});
                else if (match('=')) token_stream.push_back({TOKEN_LESS_THAN_ASSIGN, "<="});
                else token_stream.push_back({TOKEN_LESS_THAN, "<"}); break;
            case '>': if (match('>')) token_stream.push_back({TOKEN_SHIFT_RIGHT, ">>"});
                else if (match('=')) token_stream.push_back({TOKEN_GREATER_THAN_ASSIGN, ">="});
                else token_stream.push_back({TOKEN_GREATER_THAN, ">"}); break;

            case '"': scanString(); break;
            case ' ': case '\r': case '\t': break;
            case '\n': line_number++; break;

            default: {
                unsigned char uc = static_cast<unsigned char>(c);
                if (std::isalpha(uc) || c == '_') scanIdentifier();
                else if (std::isdigit(uc)) scanNumber();
                else std::cerr << "Lexer Error: Unknown char " << c << " on line " << line_number << std::endl;
                break;
            }
        }
    }
}
static size_t current_token_idx = 0;

void initLexer(const std::string& source) {
    token_stream.clear();
    current_token_idx = 0;
    
    // Feed the source string line-by-line into your existing processLine()
    std::istringstream stream(source);
    std::string line;
    while (std::getline(stream, line)) {
        process_line(line);
    }
    token_stream.push_back({ TOKEN_EOF, "EOF", 0 });
}

Token getNextTokenFromLexer() {
    if (current_token_idx < token_stream.size()) {
        return token_stream[current_token_idx++];
    }
    return { TOKEN_EOF, "EOF", 0 };
}
add:

elipsis
and
or
amp
pipe
carat
tilde
add =
sub =
mul =
div =
mod =
and =
or =
xor =
rshift =
lshift =


    


