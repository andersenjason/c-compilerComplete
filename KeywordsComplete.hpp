#ifndef KEYWORDS_H
#define KEYWORDS_H


#include <string>
#include <unordered_map>
#include "Common.hpp"

inline const std::unordered_map<std::string, TokenType> KEYWORDS = {
    {"auto", KEYWORD_AUTO}, 
    {"break", KEYWORD_BREAK},
    {"case", KEYWORD_CASE},
    {"char", KEYWORD_CHAR},
    {"const", KEYWORD_CONST},
    {"continue", KEYWORD_CONTINUE}, 
    {"default", KEYWORD_DEFAULT},
    {"do", KEYWORD_DO}, 
    {"double", KEYWORD_DOUBLE},
    {"else", KEYWORD_ELSE},
    {"enum", KEYWORD_ENUM},
    {"extern", KEYWORD_EXTERN},
    {"float", KEYWORD_FLOAT},
    {"for", KEYWORD_FOR},
    {"goto", KEYWORD_GOTO},
    {"if", KEYWORD_IF},
    {"int", KEYWORD_INT},
    {"long", KEYWORD_LONG},
    {"register", KEYWORD_REGISTER},
    {"return", KEYWORD_RETURN},
    {"short", KEYWORD_SHORT},
    {"signed", KEYWORD_SIGNED},
    {"sizeof", KEYWORD_SIZEOF},
    {"static", KEYWORD_STATIC},
    {"struct", KEYWORD_STRUCT},
    {"switch", KEYWORD_SWITCH},
    {"typedef", KEYWORD_TYPEDEF},
    {"union", KEYWORD_UNION},
    {"unsigned", KEYWORD_UNSIGNED},
    {"void", KEYWORD_VOID},
    {"volatile", KEYWORD_VOLATILE},
    {"while", KEYWORD_WHILE},
    {"inline", KEYWORD_INLINE},
    {"restrict", KEYWORD_RESTRICT},
    {"bool", KEYWORD_BOOL},
    {"complex", KEYWORD_COMPLEX},
    {"imaginary", KEYWORD_IMAGINARY},
    {"atomic", KEYWORD_ATOMIC},
    {"thread_local", KEYWORD_THREAD_LOCAL},
    {"alignas", KEYWORD_ALIGNAS},
    {"alignof", KEYWORD_ALIGNOF},
    {"generic", KEYWORD_GENERIC},
    {"static_assert", KEYWORD_STATIC_ASSERT},
};    
    
#endif    
