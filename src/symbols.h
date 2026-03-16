#ifndef SYMBOLS_H
#define SYMBOLS_H

#include <stddef.h>

typedef struct {
  char name[64];
  int address;
} Symbol;

typedef struct {
  Symbol entries[256];
  size_t count;
} SymbolTable;

void symbols_init(SymbolTable *tab);
int symbols_add(SymbolTable *tab, const char *name, int address);
int symbols_find(const SymbolTable *tab, const char *name, int *out_address);

#endif

