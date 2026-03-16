#ifndef PARSER_H
#define PARSER_H

#include <stddef.h>

#define MAX_OPERANDS 4

typedef struct {
  char label[64];
  char mnemonic[16];
  char operands[MAX_OPERANDS][32];
  size_t operand_count;
} ParsedLine;

/**
 * Parse one line of assembly.
 * On success returns 0 and fills out result. On blank/comment line returns 1.
 * On error returns -1.
 */
int parse_line(const char *line, ParsedLine *out);

#endif

