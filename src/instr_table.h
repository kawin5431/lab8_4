#ifndef INSTR_TABLE_H
#define INSTR_TABLE_H

#include <stdint.h>

typedef enum {
  FMT_R,
  FMT_I,
  FMT_S,
  FMT_B,
  FMT_U,
  FMT_J
} InstrFormat;

typedef struct {
  const char *name;
  InstrFormat fmt;
  uint8_t opcode;
  uint8_t funct3;
  uint8_t funct7;  // 0 if not used
} InstrSpec;

const InstrSpec *instr_lookup(const char *mnemonic);

#endif

