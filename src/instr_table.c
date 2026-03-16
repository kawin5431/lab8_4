#include "instr_table.h"

#include <stddef.h>
#include <string.h>

// RV32I subset as required by lab (arithmetic, immediate, memory, control)
static const InstrSpec kInstrs[] = {
    // R-type arithmetic
    {"add", FMT_R, 0x33, 0x0, 0x00},
    {"sub", FMT_R, 0x33, 0x0, 0x20},
    {"sll", FMT_R, 0x33, 0x1, 0x00},
    {"slt", FMT_R, 0x33, 0x2, 0x00},
    {"sltu", FMT_R, 0x33, 0x3, 0x00},
    {"xor", FMT_R, 0x33, 0x4, 0x00},
    {"srl", FMT_R, 0x33, 0x5, 0x00},
    {"sra", FMT_R, 0x33, 0x5, 0x20},
    {"or", FMT_R, 0x33, 0x6, 0x00},
    {"and", FMT_R, 0x33, 0x7, 0x00},

    // I-type arithmetic
    {"addi", FMT_I, 0x13, 0x0, 0},
    {"slti", FMT_I, 0x13, 0x2, 0},
    {"sltiu", FMT_I, 0x13, 0x3, 0},
    {"xori", FMT_I, 0x13, 0x4, 0},
    {"ori", FMT_I, 0x13, 0x6, 0},
    {"andi", FMT_I, 0x13, 0x7, 0},
    {"slli", FMT_I, 0x13, 0x1, 0x00},
    {"srli", FMT_I, 0x13, 0x5, 0x00},
    {"srai", FMT_I, 0x13, 0x5, 0x20},

    // Loads (I-type, opcode 0x03)
    {"lb", FMT_I, 0x03, 0x0, 0},
    {"lh", FMT_I, 0x03, 0x1, 0},
    {"lw", FMT_I, 0x03, 0x2, 0},
    {"lbu", FMT_I, 0x03, 0x4, 0},
    {"lhu", FMT_I, 0x03, 0x5, 0},

    // Stores (S-type, opcode 0x23)
    {"sb", FMT_S, 0x23, 0x0, 0},
    {"sh", FMT_S, 0x23, 0x1, 0},
    {"sw", FMT_S, 0x23, 0x2, 0},

    // Branches (B-type, opcode 0x63)
    {"beq", FMT_B, 0x63, 0x0, 0},
    {"bne", FMT_B, 0x63, 0x1, 0},
    {"blt", FMT_B, 0x63, 0x4, 0},
    {"bge", FMT_B, 0x63, 0x5, 0},
    {"bltu", FMT_B, 0x63, 0x6, 0},
    {"bgeu", FMT_B, 0x63, 0x7, 0},

    // Jumps
    {"jal", FMT_J, 0x6F, 0x0, 0},
    {"jalr", FMT_I, 0x67, 0x0, 0},
};

const InstrSpec *instr_lookup(const char *mnemonic) {
  if (!mnemonic) return NULL;
  for (size_t i = 0; i < sizeof(kInstrs) / sizeof(kInstrs[0]); ++i) {
    if (strcmp(kInstrs[i].name, mnemonic) == 0) {
      return &kInstrs[i];
    }
  }
  return NULL;
}

