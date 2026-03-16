#include "symbols.h"
#include <stdio.h>

int main(void) {
  SymbolTable tab;
  symbols_init(&tab);

  symbols_add(&tab, "start", 0);
  symbols_add(&tab, "loop", 12);

  int addr = -1;
  if (symbols_find(&tab, "loop", &addr) == 0) {
    printf("loop -> %d\n", addr);
  } else {
    printf("loop not found\n");
  }

  if (symbols_find(&tab, "missing", &addr) != 0) {
    printf("missing not found (expected)\n");
  }

  return 0;
}

