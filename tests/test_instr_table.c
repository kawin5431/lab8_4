#include "instr_table.h"
#include <stdio.h>

static void show(const char *name) {
  const InstrSpec *s = instr_lookup(name);
  if (!s) {
    printf("%s: NOT FOUND\n", name);
    return;
  }
  printf("%s: fmt=%d opcode=0x%x funct3=0x%x funct7=0x%x\n",
         name, s->fmt, s->opcode, s->funct3, s->funct7);
}

int main(void) {
  printf("=== Testing instr_table ===\n");
  show("add");
  show("sub");
  show("lw");
  show("sw");
  show("beq");
  show("jal");
  show("nope");
  return 0;
}

