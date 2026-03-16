#include "parser.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static void trim(char *s) {
  char *p = s;
  while (isspace((unsigned char)*p)) p++;
  if (p != s) memmove(s, p, strlen(p) + 1);
  size_t len = strlen(s);
  while (len > 0 && isspace((unsigned char)s[len - 1])) {
    s[--len] = '\0';
  }
}

int parse_line(const char *line_in, ParsedLine *out) {
  if (!line_in || !out) return -1;

  char buf[256];
  strncpy(buf, line_in, sizeof(buf) - 1);
  buf[sizeof(buf) - 1] = '\0';

  // Strip comments
  char *comment = strchr(buf, '#');
  if (!comment) comment = strchr(buf, ';');
  if (comment) *comment = '\0';
  trim(buf);
  if (buf[0] == '\0') return 1;  // blank/comment

  memset(out, 0, sizeof(*out));

  char *p = buf;

  // Optional label (ends with :)
  char *colon = strchr(p, ':');
  if (colon) {
    *colon = '\0';
    trim(p);
    if (strlen(p) >= sizeof(out->label)) return -1;
    strcpy(out->label, p);
    p = colon + 1;
  }

  trim(p);
  if (*p == '\0') {
    // Line with label only
    return 0;
  }

  // Mnemonic
  char *q = p;
  while (*q && !isspace((unsigned char)*q)) q++;
  if (q - p >= (int)sizeof(out->mnemonic)) return -1;
  strncpy(out->mnemonic, p, (size_t)(q - p));
  out->mnemonic[q - p] = '\0';

  p = q;
  trim(p);

  // Operands, separated by comma or whitespace
  while (*p && out->operand_count < MAX_OPERANDS) {
    // Skip leading separators
    while (*p == ',' || isspace((unsigned char)*p)) p++;
    if (*p == '\0') break;

    char *start = p;
    while (*p && *p != ',' && !isspace((unsigned char)*p)) p++;
    size_t len = (size_t)(p - start);
    if (len == 0) break;
    if (len >= sizeof(out->operands[0])) len = sizeof(out->operands[0]) - 1;
    strncpy(out->operands[out->operand_count], start, len);
    out->operands[out->operand_count][len] = '\0';
    out->operand_count++;
  }

  return 0;
}

