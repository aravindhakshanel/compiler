#include "codegen.h"

CodeGenerator* create_code_generator(){
    CodeGenerator *gen = (CodeGenerator*)malloc(sizeof(CodeGenerator));
    gen->symbol_table = create_symbol_table();
    gen->temp_count = 0;
    return gen;
}

char* new_temp(CodeGenerator *gen){
    static char temp[256];
    sprintf(temp, "t%d",gen->temp_count++);
    return temp;
}

char* generate_expression(CodeGenerator *gen, ASTNode *node){
    if(node->type == AST_NUMBER){
        return node->value;
    }else if (node->type == AST_IDENTIFIER){
        return node->value;
    }else if (node->type==AST_BINARY_OP)
    {
        char *left = generate_expression(gen, node->left);
        char *right = generate_expression(gen, node->right);
        char *temp = new_temp(gen);

        printf("%s = %s %s %s\n",temp,left,node->value, right);

        static char result[256];
        strcpy(result, temp);
        return result;
    }
    return "";

    
}

void generate_code(CodeGenerator *gen, ASTNode *node){
    if(node == NULL) return;

    if(node->type == AST_PROGRAM){
        printf("\n=====Generated Three-Address Code====\n");
        generate_code(gen,node->left);
        printf("=======================================\n\n");

    }else if (node->type == AST_VAR_DECLARATION){
        char *var_name = node->value;
        char *var_type = node->left->value;

        add_symbol(gen->symbol_table,var_name,var_type);

        char *expr_result = generate_expression(gen,node->right);
        printf("%s = %s\n", var_name, expr_result);

        generate_code(gen, node->next);
    }else if (node->type == AST_PRINT){
        printf("print %s\n", node->value);
        generate_code(gen, node->next);
    }
}

void free_code_generator(CodeGenerator *gen){
    free_symbol_table(gen->symbol_table);
    free(gen);
}
