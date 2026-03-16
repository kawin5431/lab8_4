#ifndef ENCODE_H
#define ENCODE_H

#include <stdint.h>

uint32_t encode_r(uint8_t opcode, uint8_t funct3, uint8_t funct7,
                  uint8_t rd, uint8_t rs1, uint8_t rs2);

uint32_t encode_i(uint8_t opcode, uint8_t funct3,
                  uint8_t rd, uint8_t rs1, int32_t imm);

uint32_t encode_s(uint8_t opcode, uint8_t funct3,
                  uint8_t rs1, uint8_t rs2, int32_t imm);

uint32_t encode_b(uint8_t opcode, uint8_t funct3,
                  uint8_t rs1, uint8_t rs2, int32_t imm);

uint32_t encode_j(uint8_t opcode, uint8_t rd, int32_t imm);

#endif

