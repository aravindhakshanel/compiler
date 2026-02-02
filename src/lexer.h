#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum {
    TOKEN_INT,
    TOKEN_FLOAT,
    TOKEN_PRINT,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_ASSIGN,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_MULTIPLY,
    TOKEN_DVIDE,
    TOKEN_SEMICOLON,
    TOKEN_LPAREN,
    TOKEN_RPARAN,
    TOKEN_EOF,
    TOKEN_UNKNOWN
}TokenType;

typedef struct 
{
    TokenType type;
    char lexeme[256];
    int line;
    int column;
}Token;

typedef struct {
    char *source;
    int pos;
    int line;
    int column;
    char current_char;
}Lexer;

Lexer* create_lexer(char *source);
void advance(Lexer *lexer);
void skip_whilespace(Lexer *lexer);
void skip_comment(Lexer *lexer);
Token get_next_token(Lexer *lexer);
Token get_number(Lexer *lexer);
Token get_identifier_or_keyword(Lexer *lexer);
void print_token(Token token);
void free_lexer(Lexer *lexer);

#endif
