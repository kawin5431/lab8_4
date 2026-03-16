#include "registers.h"
#include <ctype.h>
#include <stdlib.h>

static const RegisterSpec kRegisterTable[] = {
    {"x0", 0},  {"x1", 1},  {"x2", 2},  {"x3", 3},  {"x4", 4},  {"x5", 5},
    {"x6", 6},  {"x7", 7},  {"x8", 8},  {"x9", 9},  {"x10", 10},{"x11", 11},
    {"x12", 12},{"x13", 13},{"x14", 14},{"x15", 15},{"x16", 16},{"x17", 17},
    {"x18", 18},{"x19", 19},{"x20", 20},{"x21", 21},{"x22", 22},{"x23", 23},
    {"x24", 24},{"x25", 25},{"x26", 26},{"x27", 27},{"x28", 28},{"x29", 29},
    {"x30", 30},{"x31", 31},
};

int parse_register(const char *name) {
  if (!name || name[0] != 'x')
    return -1;

  char *endptr = NULL;
  long value = strtol(name + 1, &endptr, 10);
  if (name[1] == '\0' || *endptr != '\0')
    return -1;
  if (value < 0 || value > 31)
    return -1;
  return (int)value;
}

