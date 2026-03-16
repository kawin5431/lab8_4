#include "parser.h"
#include <stdio.h>

static void dump(const ParsedLine *p) {
  printf("label='%s' mnemonic='%s' ops=%zu\n",
         p->label, p->mnemonic, p->operand_count);
  for (size_t i = 0; i < p->operand_count; ++i) {
    printf("  op%zu='%s'\n", i, p->operands[i]);
  }
}

static void test_line(const char *line) {
  ParsedLine p;
  int r = parse_line(line, &p);
  printf("Line: \"%s\" -> %d\n", line, r);
  if (r == 0) dump(&p);
}

int main(void) {
  printf("=== Testing parser ===\n");
  test_line("loop: add x1, x2, x3");
  test_line("  addi x5, x0, 10   # comment");
  test_line("label_only:");
  test_line("   # full line comment");
  test_line("");
  return 0;
}

