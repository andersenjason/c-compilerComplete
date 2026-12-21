#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <cctype>
#include <vector>
#include "Common.hpp"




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
            case ':': token_stream.push_back({ TOKEN_COLON, ":" });
            case '.': 
                if (idx + 1 == '.' && idx + 2 == '.') { 
                    token_stream.push_back({TOKEN_ELYPSIS});
                    advance(idx + 2)
                }else{
                    currentToken.type ==({ TOKEN_DOT});
                } break;
            case '&':
                if (idx + 1 == &) {
                    token_stream.push_back(match('=') ? Token{AND_ASSIGN}
                }
                if (idx == & && idx + 1 == &) {
                    token_stream.push_back({TOKEN_AND}) : Token{TOKEN_AMP};        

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



or

pipe
carat
tilde
add =
sub =
mul =
div =
mod =
or =
xor =
rshift =
lshift =


    


