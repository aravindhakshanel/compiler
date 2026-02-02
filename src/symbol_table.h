#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOLS 100

typedef struct{
    char name[256];
    char type[256];
    int value;
}Symbol;

typedef struct {
    Symbol symbols[MAX_SYMBOLS];
    int count;
}SymbolTable;

SymbolTable* create_symbol_table();
void add_symbol(SymbolTable *table,char *name,char *type);
Symbol* lookup_symbol(SymbolTable *table, char *name);
void print_symbol_table(SymbolTable *table);
void free_symbol_table(SymbolTable *table);

#endif