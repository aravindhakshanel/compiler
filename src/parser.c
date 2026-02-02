#include "parser.h"

Parser* create_parser(Lexer *lexer){
    Parser *parser = (Parser*)malloc(sizeof(Parser));
    parser->lexer = lexer;
    parser->current_token = get_next_token(lexer);
    return parser;
}

ASTNode* create_ast_node(ASTNodeType type, char *value){
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = type;
    if(value){
        strcpy(node->value, value);
    }else{
        node->value[0]='\0';
    }
    node->left = NULL;
    node->right = NULL;
    node->next = NULL;
    return node;
}

void eat(Parser *parser,TokenType type){
    if(parser->current_token.type == type){
        parser->current_token = get_next_token(parser->lexer);
    }else {
        fprintf(stderr,"Syntax error at line %d: Expected token type %d\n",parser->current_token.line,type);
        exit(1);
    }
}

//check is it number or identifier or expression
ASTNode* parse_factor(Parser *parser){
    Token token = parser->current_token;

    if(token.type == TOKEN_NUMBER){
        eat(parser,TOKEN_NUMBER);
        return create_ast_node(AST_NUMBER, token.lexeme);
    }else if (token.type == TOKEN_IDENTIFIER){
        eat(parser,TOKEN_IDENTIFIER);
        return create_ast_node(AST_IDENTIFIER, token.lexeme);
    }else if(token.type == TOKEN_LPAREN){
        eat(parser, TOKEN_LPAREN);
        ASTNode *node = parse_expression(parser);
        eat(parser, TOKEN_RPARAN);
        return node;
    }

    fprintf(stderr, "Syntax error: unexpected token at line %d\n",token.line);
    exit(1);
}

ASTNode* parse_term(Parser *parser){
    ASTNode *node = parse_factor(parser);

    while(parser->current_token.type==TOKEN_MULTIPLY || parser->current_token.type==TOKEN_DVIDE){
        Token op = parser->current_token;

        if(op.type==TOKEN_MULTIPLY){
            eat(parser, TOKEN_MULTIPLY);
        }else{
            eat(parser, TOKEN_DVIDE);
        }

        ASTNode *op_node = create_ast_node(AST_BINARY_OP,op.lexeme);
        op_node->left = node;
        op_node->right = parse_factor(parser);
        node = op_node;
    }

    return node;
}


ASTNode* parse_expression(Parser *parser){
    ASTNode *node = parse_term(parser);

    while (parser->current_token.type==TOKEN_PLUS || parser->current_token.type==TOKEN_MINUS)
    {
        Token op = parser->current_token;

        if(op.type==TOKEN_PLUS){
            eat(parser,TOKEN_PLUS);
        }else{
            eat(parser,TOKEN_MINUS);
        }

        ASTNode *op_node = create_ast_node(AST_BINARY_OP,op.lexeme);
        op_node->left = node;
        op_node->right = parse_term(parser);
        node = op_node;
    }
    return node;
    
}


ASTNode* parse_var_declaration(Parser *parser){
    char type[256];

    if(parser->current_token.type == TOKEN_INT){
        strcpy(type,"int");
        eat(parser, TOKEN_INT);
    }else{
        strcpy(type,"float");
        eat(parser, TOKEN_FLOAT);
    }

    Token id = parser->current_token;
    eat(parser, TOKEN_IDENTIFIER);
    eat(parser, TOKEN_ASSIGN);

    ASTNode *node = create_ast_node(AST_VAR_DECLARATION,id.lexeme);
    node->left = create_ast_node(AST_IDENTIFIER,type);
    node->right = parse_expression(parser);

    eat(parser, TOKEN_SEMICOLON);
    return node;
}

ASTNode* parse_print(Parser *parser){
    eat(parser,TOKEN_PRINT);

    Token id = parser->current_token;
    if(parser->current_token.type!=TOKEN_IDENTIFIER){
        fprintf(stderr, "Syntax error at line %d: Expected identifier after 'print'\n",parser->current_token.line);
        
        exit(1);
    }
    eat(parser,TOKEN_IDENTIFIER);

    ASTNode *node = create_ast_node(AST_PRINT, id.lexeme);

    eat(parser, TOKEN_SEMICOLON);
    return node;
}

ASTNode* parse_statement(Parser *parser){
    if(parser->current_token.type == TOKEN_INT || parser->current_token.type == TOKEN_FLOAT){
        return parse_var_declaration(parser);
    }else if(parser->current_token.type==TOKEN_PRINT){
        return parse_print(parser);
    }

    fprintf(stderr, "Syntax error: unexpected statement at line %d\n",parser->current_token.line);
    exit(1);
}

ASTNode* parse_program(Parser *parser){
    ASTNode *program = create_ast_node(AST_PROGRAM, "program");
    ASTNode *current = NULL;

    while(parser->current_token.type != TOKEN_EOF){
        ASTNode *stmt = parse_statement(parser);
       
        if(current == NULL){
            program->left = stmt;
            current = stmt;
        }else{
            current->next = stmt;
            current = stmt;
        }

    }
    return program;
}


void print_ast(ASTNode *node, int indent){
    if(node == NULL)return;

    const char* node_names[] = {"PROGRAM","VAR_DECL","ASSIGN","PRINT","BINARY_OP","NUMBER","IDENTIFIER"};

    for (int i=0; i< indent; i++) printf("  ");
    printf("%s",node_names[node->type]);
    if(strlen(node->value)>0){
        printf("(%s)",node->value);
    }
    printf("\n");
    print_ast(node->left, indent+1);
    print_ast(node->right, indent+1);
    print_ast(node->next, indent);
}

void free_ast(ASTNode *node){
    if(node==NULL) return;
    free_ast(node->left);
    free_ast(node->right);
    free_ast(node->next);
    free(node);
}

void free_parser(Parser *parser){
    free(parser);
}