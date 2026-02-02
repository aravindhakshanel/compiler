#include "symbol_table.h"

SymbolTable* create_symbol_table(){
    SymbolTable *table = (SymbolTable*)malloc(sizeof(SymbolTable));
    table->count = 0;
    return table;
}

void add_symbol(SymbolTable *table,char *name, char *type){
    if(table->count>=MAX_SYMBOLS){
        fprintf(stderr,"Symbol table overflow\n");
        exit(1);
    }

    strcpy(table->symbols[table->count].name, name);
    strcpy(table->symbols[table->count].type, type);
    table->symbols[table->count].value = 0;
    table->count++;
}


Symbol* lookup_symbol(SymbolTable *table, char *name){
    for(int i=0; i<table->count;i++){
        if(strcmp(table->symbols[i].name, name)==0){
            return &table->symbols[i];
        }
    }
    return NULL;
}

void print_symbol_table(SymbolTable *table){
    printf("\n=== Symbol Table ==\n");
    for(int i=0;i<table->count;i++){
        printf("%-15s %-10s %d\n",
        table->symbols[i].name,
        table->symbols[i].type,
        table->symbols[i].value);
    }
    printf("=======================\n\n");
}

void free_symbol_table(SymbolTable *table){
    free(table);
}