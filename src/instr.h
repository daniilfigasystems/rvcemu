/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _RVINSTR_
#define _RVINSTR_

#define RV_INSTR_TYPE_LOAD   0x03
#define RV_INSTR_TYPE_IARITH 0x13
#define RV_INSTR_TYPE_STORE  0x23
#define RV_INSTR_TYPE_ARITH  0x33

struct rvrtype {
    unsigned char opcode;
    unsigned char rd;
    unsigned char funct3;
    unsigned char rs1;
    unsigned char rs2;
    unsigned char funct7;
};

struct rvitype {
    unsigned char opcode;
    unsigned char rd;
    unsigned char funct3;
    unsigned char rs1;
    unsigned short imm;
};

struct rvstype {
    unsigned char opcode;
    unsigned char imm4;
    unsigned char funct3;
    unsigned char rs1;
    unsigned char rs2;
    unsigned char imm11;
};

struct rvbtype {
    unsigned char opcode;
    unsigned char imm11;
    unsigned char imm4;
    unsigned char funct3;
    unsigned char rs1;
    unsigned char rs2;
    unsigned char imm10;
    unsigned char imm12;
};

struct rvutype {
    unsigned char opcode;
    unsigned char rd;
    unsigned int imm;
};

struct rvjtype {
    unsigned char opcode;
    unsigned char rd;
    unsigned char imm19;
    unsigned char imm11;
    unsigned short imm10;
    unsigned char imm20;
};

#endif /* !_RVINSTR_! */