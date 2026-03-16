#include "registers.h"
#include <stdio.h>

static void expect(const char *name, int expected) {
  int got = parse_register(name);
  if (got == expected) {
    printf("[OK]   %s -> %d\n", name, got);
  } else {
    printf("[FAIL] %s -> %d (expected %d)\n", name, got, expected);
  }
}

int main(void) {
  printf("=== Testing register parser ===\n");
  expect("x0", 0);
  expect("x5", 5);
  expect("x31", 31);
  expect("x32", -1);
  expect("x-1", -1);
  expect("x", -1);
  expect("y1", -1);
  return 0;
}

