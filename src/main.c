#include "lexer.h"
#include "parser.h"
#include "codegen.h"

char* read_file(const char *filename){
    FILE *file = fopen(filename, "r");
    if(!file){
        fprintf(stderr, "Error: Cannot open file %s\n", filename);
        exit(1);
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *content = (char*)calloc(length+10,sizeof(char));
    if (!content) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        fclose(file);
        exit(1);
    }
    size_t bytes_read = fread(content, 1, length, file);
    content[bytes_read] = '\0';

    fclose(file);
    return content;
}

int main(int argc, char *argv[]){
    if(argc!=2){
        printf("Usage: %s <source_file>\n",argv[0]);
        return 1;
    }

    char *source = read_file(argv[1]);
    printf("===Source Code===\n%s\n",source);

     // ADD THIS: Print each character with its ASCII value
    printf("\n=== Debug: Character Analysis ===\n");
    for (int i = 0; source[i] != '\0'; i++) {
        if (source[i] == '\n') {
            printf("[%d: \\n (newline)]\n", i);
        } else if (source[i] == '\r') {
            printf("[%d: \\r (carriage return)]\n", i);
        } else if (source[i] < 32) {
            printf("[%d: \\x%02x (control char)]\n", i, (unsigned char)source[i]);
        } else {
            printf("[%d: '%c']\n", i, source[i]);
        }
    }
    printf("=== End Debug ===\n\n");
    
    // Lexical Analysis
    Lexer *lexer = create_lexer(source);
    
    // ADD THIS: Print all tokens before parsing
    printf("=== Debug: All Tokens ===\n");
    Token debug_token;
    Lexer *debug_lexer = create_lexer(source);
    do {
        debug_token = get_next_token(debug_lexer);
        print_token(debug_token);
    } while (debug_token.type != TOKEN_EOF);
    free_lexer(debug_lexer);
    printf("=== End Tokens ===\n\n");

    



    Parser *parser = create_parser(lexer);

    ASTNode *ast = parse_program(parser);

    printf("\n==== Abstract Syntax Tree ===\n");
    print_ast(ast, 0);
    printf("\n");

    CodeGenerator *gen = create_code_generator();
    generate_code(gen, ast);

    print_symbol_table(gen->symbol_table);

    free_ast(ast);
    free_parser(parser);
    free_lexer(lexer);
    free_code_generator(gen);
    free(source);

    return 0;
}