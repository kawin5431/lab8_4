#include "symbols.h"

#include <string.h>

void symbols_init(SymbolTable *tab) {
  if (!tab) return;
  tab->count = 0;
}

int symbols_add(SymbolTable *tab, const char *name, int address) {
  if (!tab || !name) return -1;
  if (tab->count >= sizeof(tab->entries) / sizeof(tab->entries[0])) return -1;
  // Check duplicate
  for (size_t i = 0; i < tab->count; ++i) {
    if (strcmp(tab->entries[i].name, name) == 0) return -1;
  }
  Symbol *s = &tab->entries[tab->count++];
  strncpy(s->name, name, sizeof(s->name) - 1);
  s->name[sizeof(s->name) - 1] = '\0';
  s->address = address;
  return 0;
}

int symbols_find(const SymbolTable *tab, const char *name, int *out_address) {
  if (!tab || !name || !out_address) return -1;
  for (size_t i = 0; i < tab->count; ++i) {
    if (strcmp(tab->entries[i].name, name) == 0) {
      *out_address = tab->entries[i].address;
      return 0;
    }
  }
  return -1;
}

