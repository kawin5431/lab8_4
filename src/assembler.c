#include "assembler.h"

#include "encode.h"
#include "instr_table.h"
#include "parser.h"
#include "registers.h"
#include "symbols.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int32_t parse_imm(const char *s) {
  return (int32_t)strtol(s, NULL, 0);
}

static int pass1_build_symbols(FILE *in, SymbolTable *syms) {
  symbols_init(syms);
  char line[256];
  int pc = 0;
  while (fgets(line, sizeof(line), in)) {
    ParsedLine pl;
    int r = parse_line(line, &pl);
    if (r == 1) continue;  // blank/comment
    if (r < 0) return -1;
    if (pl.label[0] != '\0') {
      if (symbols_add(syms, pl.label, pc) != 0) {
        fprintf(stderr, "Duplicate label: %s\n", pl.label);
        return -1;
      }
    }
    if (pl.mnemonic[0] != '\0')
      pc += 4;
  }
  return 0;
}

static int encode_parsed(const ParsedLine *pl, const SymbolTable *syms,
                         int pc, uint32_t *out_word) {
  const InstrSpec *spec = instr_lookup(pl->mnemonic);
  if (!spec) {
    fprintf(stderr, "Unknown instruction: %s\n", pl->mnemonic);
    return -1;
  }

  uint32_t word = 0;

  switch (spec->fmt) {
  case FMT_R: {
    if (pl->operand_count != 3) return -1;
    int rd = parse_register(pl->operands[0]);
    int rs1 = parse_register(pl->operands[1]);
    int rs2 = parse_register(pl->operands[2]);
    if (rd < 0 || rs1 < 0 || rs2 < 0) return -1;
    word = encode_r(spec->opcode, spec->funct3, spec->funct7,
                    (uint8_t)rd, (uint8_t)rs1, (uint8_t)rs2);
    break;
  }
  case FMT_I: {
    if (strcmp(spec->name, "jalr") == 0 || spec->opcode == 0x03) {
      // Loads and jalr: rd, imm(rs1)
      if (pl->operand_count != 2) return -1;
      int rd = parse_register(pl->operands[0]);
      char *paren = strchr(pl->operands[1], '(');
      char imm_str[32];
      char reg_str[32];
      if (paren) {
        *paren = '\0';
        strncpy(imm_str, pl->operands[1], sizeof(imm_str) - 1);
        imm_str[sizeof(imm_str) - 1] = '\0';
        char *close = strchr(paren + 1, ')');
        if (!close) return -1;
        *close = '\0';
        strncpy(reg_str, paren + 1, sizeof(reg_str) - 1);
        reg_str[sizeof(reg_str) - 1] = '\0';
      } else {
        return -1;
      }
      int rs1 = parse_register(reg_str);
      int32_t imm = parse_imm(imm_str);
      if (rd < 0 || rs1 < 0) return -1;
      word = encode_i(spec->opcode, spec->funct3,
                      (uint8_t)rd, (uint8_t)rs1, imm);
    } else {
      // arithmetic immediates: rd, rs1, imm
      if (pl->operand_count != 3) return -1;
      int rd = parse_register(pl->operands[0]);
      int rs1 = parse_register(pl->operands[1]);
      int32_t imm = parse_imm(pl->operands[2]);
      if (rd < 0 || rs1 < 0) return -1;
      word = encode_i(spec->opcode, spec->funct3,
                      (uint8_t)rd, (uint8_t)rs1, imm);
    }
    break;
  }
  case FMT_S: {
    // stores: rs2, imm(rs1)
    if (pl->operand_count != 2) return -1;
    int rs2 = parse_register(pl->operands[0]);
    char *paren = strchr(pl->operands[1], '(');
    char imm_str[32];
    char reg_str[32];
    if (paren) {
      *paren = '\0';
      strncpy(imm_str, pl->operands[1], sizeof(imm_str) - 1);
      imm_str[sizeof(imm_str) - 1] = '\0';
      char *close = strchr(paren + 1, ')');
      if (!close) return -1;
      *close = '\0';
      strncpy(reg_str, paren + 1, sizeof(reg_str) - 1);
      reg_str[sizeof(reg_str) - 1] = '\0';
    } else {
      return -1;
    }
    int rs1 = parse_register(reg_str);
    int32_t imm = parse_imm(imm_str);
    if (rs1 < 0 || rs2 < 0) return -1;
    word = encode_s(spec->opcode, spec->funct3,
                    (uint8_t)rs1, (uint8_t)rs2, imm);
    break;
  }
  case FMT_B: {
    // beq rs1, rs2, label
    if (pl->operand_count != 3) return -1;
    int rs1 = parse_register(pl->operands[0]);
    int rs2 = parse_register(pl->operands[1]);
    int label_addr = 0;
    if (symbols_find(syms, pl->operands[2], &label_addr) != 0) {
      fprintf(stderr, "Unknown label: %s\n", pl->operands[2]);
      return -1;
    }
    int32_t offset = label_addr - pc;
    word = encode_b(spec->opcode, spec->funct3,
                    (uint8_t)rs1, (uint8_t)rs2, offset);
    break;
  }
  case FMT_J: {
    // jal rd, label
    if (pl->operand_count != 2) return -1;
    int rd = parse_register(pl->operands[0]);
    int label_addr = 0;
    if (symbols_find(syms, pl->operands[1], &label_addr) != 0) {
      fprintf(stderr, "Unknown label: %s\n", pl->operands[1]);
      return -1;
    }
    int32_t offset = label_addr - pc;
    word = encode_j(spec->opcode, (uint8_t)rd, offset);
    break;
  }
  case FMT_U:
  default:
    return -1;
  }

  *out_word = word;
  return 0;
}

int assemble_file(const char *input_path, const char *output_path) {
  FILE *in = fopen(input_path, "r");
  if (!in) {
    perror("open input");
    return -1;
  }
  SymbolTable syms;
  if (pass1_build_symbols(in, &syms) != 0) {
    fclose(in);
    return -1;
  }
  rewind(in);

  FILE *out = output_path ? fopen(output_path, "w") : stdout;
  if (!out) {
    perror("open output");
    fclose(in);
    return -1;
  }

  char line[256];
  int pc = 0;
  while (fgets(line, sizeof(line), in)) {
    ParsedLine pl;
    int r = parse_line(line, &pl);
    if (r == 1) continue;
    if (r < 0) {
      fprintf(stderr, "Parse error\n");
      fclose(in);
      if (out != stdout) fclose(out);
      return -1;
    }
    if (pl.mnemonic[0] == '\0') continue;

    uint32_t word = 0;
    if (encode_parsed(&pl, &syms, pc, &word) != 0) {
      fprintf(stderr, "Encode error at PC %d\n", pc);
      fclose(in);
      if (out != stdout) fclose(out);
      return -1;
    }
    fprintf(out, "0x%08x\n", word);
    pc += 4;
  }

  fclose(in);
  if (out != stdout) fclose(out);
  return 0;
}

