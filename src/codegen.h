#ifndef CODEGEN_H
#define CODEGEN_H

#include "parser.h"
#include "symbol_table.h"

typedef struct {
    SymbolTable *symbol_table;
    int temp_count;
}CodeGenerator;

CodeGenerator* create_code_generator();
void generate_code(CodeGenerator *gen, ASTNode *node);
char* generate_expression(CodeGenerator *gen, ASTNode *node);
char* new_temp(CodeGenerator *gen);
void free_code_generator(CodeGenerator *gen);

#endif