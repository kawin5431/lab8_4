#include "encode.h"

uint32_t encode_r(uint8_t opcode, uint8_t funct3, uint8_t funct7,
                  uint8_t rd, uint8_t rs1, uint8_t rs2) {
  return ((uint32_t)funct7 << 25) |
         ((uint32_t)rs2 << 20) |
         ((uint32_t)rs1 << 15) |
         ((uint32_t)funct3 << 12) |
         ((uint32_t)rd << 7) |
         opcode;
}

uint32_t encode_i(uint8_t opcode, uint8_t funct3,
                  uint8_t rd, uint8_t rs1, int32_t imm) {
  uint32_t uimm = (uint32_t)(imm & 0xFFF);
  return (uimm << 20) |
         ((uint32_t)rs1 << 15) |
         ((uint32_t)funct3 << 12) |
         ((uint32_t)rd << 7) |
         opcode;
}

uint32_t encode_s(uint8_t opcode, uint8_t funct3,
                  uint8_t rs1, uint8_t rs2, int32_t imm) {
  uint32_t uimm = (uint32_t)(imm & 0xFFF);
  uint32_t imm4_0 = uimm & 0x1F;
  uint32_t imm11_5 = (uimm >> 5) & 0x7F;
  return (imm11_5 << 25) |
         ((uint32_t)rs2 << 20) |
         ((uint32_t)rs1 << 15) |
         ((uint32_t)funct3 << 12) |
         (imm4_0 << 7) |
         opcode;
}

uint32_t encode_b(uint8_t opcode, uint8_t funct3,
                  uint8_t rs1, uint8_t rs2, int32_t imm) {
  // Branch immediates are multiples of 2; encode bits [12|10:5|4:1|11]
  uint32_t uimm = (uint32_t)(imm & 0x1FFF);  // 13 bits for safety
  uint32_t bit11 = (uimm >> 11) & 0x1;
  uint32_t bit12 = (uimm >> 12) & 0x1;
  uint32_t bits10_5 = (uimm >> 5) & 0x3F;
  uint32_t bits4_1 = (uimm >> 1) & 0xF;
  return (bit12 << 31) |
         (bits10_5 << 25) |
         ((uint32_t)rs2 << 20) |
         ((uint32_t)rs1 << 15) |
         ((uint32_t)funct3 << 12) |
         (bits4_1 << 8) |
         (bit11 << 7) |
         opcode;
}

uint32_t encode_j(uint8_t opcode, uint8_t rd, int32_t imm) {
  // J-type: [20|10:1|11|19:12]
  uint32_t uimm = (uint32_t)(imm & 0x1FFFFF);  // 21 bits
  uint32_t bit20 = (uimm >> 20) & 0x1;
  uint32_t bits10_1 = (uimm >> 1) & 0x3FF;
  uint32_t bit11 = (uimm >> 11) & 0x1;
  uint32_t bits19_12 = (uimm >> 12) & 0xFF;
  return (bit20 << 31) |
         (bits19_12 << 12) |
         (bit11 << 20) |
         (bits10_1 << 21) |
         ((uint32_t)rd << 7) |
         opcode;
}

