#include "encode.h"
#include <stdio.h>

int main(void) {
  uint32_t add = encode_r(0x33, 0x0, 0x00, 1, 2, 3);
  uint32_t addi = encode_i(0x13, 0x0, 1, 2, 10);
  uint32_t beq = encode_b(0x63, 0x0, 1, 2, 8);

  printf("add  = 0x%08x\n", add);
  printf("addi = 0x%08x\n", addi);
  printf("beq  = 0x%08x\n", beq);

  return 0;
}

