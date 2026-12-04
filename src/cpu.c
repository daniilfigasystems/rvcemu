/* SPDX-License-Identifier: GPL-2.0-only */
#include "cpu.h"
#include "instr.h"

static int rvmemset(void *dst, int v, unsigned long n)
{
    unsigned long i;
    char *a;

    a = (char *)dst;

    for (i = 0; i < n; i++) {
        *a = v;
        a++;
    }

    return n;
}

RV_STATUS rvinitstate(struct rvstate *state, rvreadmemfunc readfunc, rvwritememfunc writefunc)
{
    if (state == NULL || readfunc == NULL || writefunc == NULL) {
        return RV_ST_FAILURE;
    }

    rvmemset(state, 0, sizeof(struct rvstate));

    return RV_ST_SUCCESS;
}

struct rvrtype rvdecoder(rvinstr instr)
{
    struct rvrtype decoded;

    decoded.opcode = instr & 0x7F;
    decoded.rd = (instr >> 7) & 0x1F;
    decoded.funct3 = (instr >> 12) & 0x07;
    decoded.rs1 = (instr >> 15) & 0x1F;
    decoded.rs2 = (instr >> 20) & 0x1F;
    decoded.funct7 = (instr >> 25) & 0x7F;

    return decoded;
}

struct rvitype rvdecodei(rvinstr instr)
{
    struct rvitype decoded;

    decoded.opcode = instr & 0x7F;
    decoded.rd = (instr >> 7) & 0x1F;
    decoded.funct3 = (instr >> 12) & 0x07;
    decoded.rs1 = (instr >> 15) & 0x1F;
    decoded.imm = (instr >> 20) & 0xFFF;
    if (decoded.imm & 0x800) {
        decoded.imm |= 0xF000;
    }

    return decoded;
}

struct rvstype rvdecodes(rvinstr instr)
{
    struct rvstype decoded;

    decoded.opcode = instr & 0x7F;
    decoded.imm4 = (instr >> 7) & 0x1F;
    decoded.funct3 = (instr >> 12) & 0x07;
    decoded.rs1 = (instr >> 15) & 0x1F;
    decoded.rs2 = (instr >> 20) & 0x1F;
    decoded.imm11 = (instr >> 25) & 0x7F;
    if (decoded.imm11 & 0x40) {
        decoded.imm11 |= 0x80;
    }

    return decoded;
}

struct rvbtype rvdecodeb(rvinstr instr)
{
    struct rvbtype decoded;

    decoded.opcode = instr & 0x7F;
    decoded.imm11 = (instr >> 7) & 0x01;
    decoded.imm4 = (instr >> 8) & 0x0F;
    decoded.funct3 = (instr >> 12) & 0x07;
    decoded.rs1 = (instr >> 15) & 0x1F;
    decoded.rs2 = (instr >> 20) & 0x1F;
    decoded.imm10 = (instr >> 25) & 0x3F;
    decoded.imm12 = (instr >> 31) & 0x01;

    return decoded;
}

short rvimmb(struct rvbtype d)
{
    unsigned short raw;
    
    raw = ((d.imm12 & 0x01) << 12) |
            ((d.imm11 & 0x01) << 11) |
            ((d.imm10 & 0x3F) << 5)  |
            ((d.imm4  & 0x0F) << 1);

    if (raw & 0x1000) {
        raw |= 0xE000;
    }

    return (short)raw;
}

struct rvutype rvdecodeu(rvinstr instr)
{
    struct rvutype decoded;

    decoded.opcode = instr & 0x7F;
    decoded.rd = (instr >> 7) & 0x1F;
    decoded.imm = (instr >> 12) & 0xFFFFF;

    return decoded;
}

struct rvjtype rvdecodej(rvinstr instr)
{
    struct rvjtype decoded;

    decoded.opcode = instr & 0x7F;
    decoded.rd = (instr >> 7)  & 0x1F;
    decoded.imm19 = (instr >> 12) & 0xFF;
    decoded.imm11 = (instr >> 20) & 0x01;
    decoded.imm10 = (instr >> 21) & 0x3FF;
    decoded.imm20 = (instr >> 31) & 0x01;

    return decoded;
}

int rvimmj(struct rvjtype d)
{
    unsigned int raw;

    raw = ((d.imm20 & 0x01) << 20) |
            ((d.imm19 & 0xFF) << 12) |
            ((d.imm11 & 0x01) << 11) |
            ((d.imm10 & 0x3FF) << 1);

    if (raw & 0x100000) {
        raw |= 0xFFE00000;
    }

    return (int)raw;
}

rvinstr rvfetch(struct rvstate *state)
{
    rvinstr instr;

    instr = RDMEMD(GPR(RV_REG_PC));

    return instr;
}

RV_STATUS rvstep(struct rvstate *state)
{
    struct rvrtype rtype;
    struct rvitype itype;
    struct rvstype stype;
    struct rvbtype btype;
    struct rvutype utype;
    struct rvjtype jtype;
    rvinstr instr;

    instr = rvfetch(state);

    switch (instr & 0x7F) {
        case RV_INSTR_TYPE_LOAD:
            itype = rvdecodei(instr);

            switch(itype.funct3) {
                case 0x00: /* LB (I) */
                    GPR(itype.rd) = RDMEMB(GPR(itype.rs1) + itype.imm);
                    break;
                case 0x01: /* LH (I) */
                    GPR(itype.rd) = RDMEMW(GPR(itype.rs1) + itype.imm);
                    break;
                case 0x02: /* LW (I) */
                    GPR(itype.rd) = RDMEMD(GPR(itype.rs1) + itype.imm);
                    break;
                case 0x04: /* LBU (I) */
                    GPR(itype.rd) = (unsigned long)RDMEMB(GPR(itype.rs1) + itype.imm);
                    break;
                case 0x05: /* LHU (I) */
                    GPR(itype.rd) = (unsigned long)RDMEMW(GPR(itype.rs1) + itype.imm);
                    break;
            }
            break;
    }
}