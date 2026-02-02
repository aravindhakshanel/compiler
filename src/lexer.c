#include "lexer.h"

Lexer* create_lexer(char *source){
    Lexer *lexer = (Lexer*)malloc(sizeof(Lexer));
    lexer->source = source;
    lexer->pos = 0;
    lexer->line = 1;
    lexer->column = 1;
    lexer->current_char = source[0];
    return lexer;
}

void advance(Lexer *lexer){
    lexer->pos++;
    lexer->column++;
    if(lexer->current_char == '\n'){
        lexer->line++;
        lexer->column = 1;
    }

    if(lexer->pos<(int)strlen(lexer->source)){
        lexer->current_char = lexer->source[lexer->pos];

    }else{
        lexer->current_char = '\0';
    }
}

void skip_whitespace(Lexer *lexer){
    while(lexer->current_char !='\0' && isspace(lexer->current_char)){
        advance(lexer);
    }
}

void skip_comment(Lexer *lexer){
    if(lexer->current_char=='/' && lexer->source[lexer->pos+1]=='/'){
        while(lexer->current_char!='\n' && lexer->current_char!='\0'){
            advance(lexer);
        }
    }
}

//Numbers
Token get_number(Lexer *lexer){
    Token token;
    token.type =TOKEN_NUMBER;
    token.line = lexer->line;
    token.column = lexer->column;

    int i=0;
    while(isdigit(lexer->current_char) || lexer->current_char == '.'){
        token.lexeme[i++] = lexer->current_char;
        advance(lexer);
    }

    token.lexeme[i] ='\0';

    return token;
}

//identifiers
Token get_identifier_or_keyword(Lexer *lexer){
    Token token;
    token.line = lexer->line;
    token.column = lexer->column;

    int i=0;
    while(isalnum(lexer->current_char)|| lexer->current_char=='_'){
        token.lexeme[i++]=lexer->current_char;
        advance(lexer);
    }

    token.lexeme[i] ='\0';

    if(strcmp(token.lexeme,"int")==0){
        token.type = TOKEN_INT;
    }else if (strcmp(token.lexeme,"float")==0)
    {
        token.type = TOKEN_FLOAT;
    }else if (strcmp(token.lexeme, "print")==0)
    {
        token.type = TOKEN_PRINT;
    }else {
        token.type = TOKEN_IDENTIFIER;
    }

    return token;
    
}

Token get_next_token(Lexer *lexer){
    Token token;
    while(lexer->current_char!='\0'){
        if(isspace(lexer->current_char)){
            skip_whitespace(lexer);
            continue;
        }

        if(lexer->current_char=='/' && lexer->source[lexer->pos +1]=='/'){
            skip_comment(lexer);
            continue;
        }

        if(isdigit(lexer->current_char)){
            return get_number(lexer);
        }

        if(isalnum(lexer->current_char)||lexer->current_char=='_'){
            return get_identifier_or_keyword(lexer);
        }

        //operations 
        token.line = lexer->line;
        token.column = lexer->column;
        token.lexeme[0] = lexer->current_char;
        token.lexeme[1] = '\0';

        switch(lexer->current_char){
            case '=':
            token.type = TOKEN_ASSIGN;
            advance(lexer);
            return token;

            case '+':
            token.type = TOKEN_PLUS;
            advance(lexer);
            return token;

            case '-':
            token.type = TOKEN_MINUS;
            advance(lexer);
            return token;

            case '*':
            token.type = TOKEN_MULTIPLY;
            advance(lexer);
            return token;

            case '/':
            token.type = TOKEN_DVIDE;
            advance(lexer);
            return token;

            case ';':
            token.type = TOKEN_SEMICOLON;
            advance(lexer);
            return token;

            case '(':
            token.type = TOKEN_LPAREN;
            advance(lexer);
            return token;

            case ')':
            token.type = TOKEN_RPARAN;
            advance(lexer);
            return token;

            default : 
            token.type = TOKEN_UNKNOWN;
            advance(lexer);
            return token;
        }
    }

    token.type = TOKEN_EOF;
    token.lexeme[0] = '\0';
    token.line = lexer->line;
    token.column = lexer->column;
    return token;
}

void print_token(Token token){
    const char* token_names[]={
        "INT","FLOAT","PRINT","IDENTIFIER","NUMBER","ASSIGN","PLUS","MINUS","MULTIPLY","DIVIDE","SEMICOLON","LPAREN","RPAREN","EOF","UNKNOWN"
    };

    printf("Token(%s, '%s', Line: %d, Col: %d)\n",token_names[token.type],token.lexeme,token.line,token.column);

}

void free_lexer(Lexer *lexer){
    free(lexer);
}