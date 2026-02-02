#ifndef PARSER_H
#define PARSER_H
#include "lexer.h"

typedef enum {
    AST_PROGRAM,
    AST_VAR_DECLARATION,
    AST_ASSIGNMENT,
    AST_PRINT,
    AST_BINARY_OP,
    AST_NUMBER,
    AST_IDENTIFIER
}ASTNodeType;

typedef struct ASTNode
{
    ASTNodeType type;
    char value[256];
    struct ASTNode *left;
    struct ASTNode *right;
    struct ASTNode *next;
    
}ASTNode;

typedef struct {
    Lexer *lexer;
    Token current_token;
}Parser;

Parser* create_parser(Lexer *lexer);
void eat(Parser *parser, TokenType type);
ASTNode* parse_program(Parser *parser);
ASTNode* parse_statement(Parser *parser);
ASTNode* parse_var_declaration(Parser *parser);
ASTNode* parse_assignment(Parser *parser);
ASTNode* parse_print(Parser *parser);
ASTNode* parse_expression(Parser *parser);
ASTNode* parse_term(Parser *parser);
ASTNode* parse_factor(Parser *parser);
ASTNode* create_ast_node(ASTNodeType type, char *value);
void print_ast(ASTNode *node, int indent);
void free_ast(ASTNode *node);
void free_parser(Parser *parser);


#endif