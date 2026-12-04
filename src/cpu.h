/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _RVCPU_
#define _RVCPU_

#ifndef NULL
#define NULL           ((void *)0)
#endif

#define RV_STATUS      int
#define RV_ST_SUCCESS  0
#define RV_ST_FAILURE  -1

#define RV_REGS_COUNT  33 /* Registers count */
#define RV_FREGS_COUNT 33 /* Floating point registers count */
#define RV_CREGS_COUNT 4096 /* CSR Registers count */

#define RV_REG_PC      0x20 /* PC Register number in array */
#define RV_FREG_FSR    0x20 /* FP Status register number in array */

#define RV_MEM_BYTE    0
#define RV_MEM_WORD    1
#define RV_MEM_DWORD   2
#define RV_MEM_QWORD   3

#define RDMEMB(a)      state->rvfuncs.readfunc(state, a, RV_MEM_BYTE)
#define RDMEMW(a)      state->rvfuncs.readfunc(state, a, RV_MEM_WORD)
#define RDMEMD(a)      state->rvfuncs.readfunc(state, a, RV_MEM_DWORD)
#define RDMEMQ(a)      state->rvfuncs.readfunc(state, a, RV_MEM_QWORD)
#define WRMEMB(a, v)   state->rvfuncs.writefunc(state, a, v, RV_MEM_BYTE)
#define WRMEMW(a, v)   state->rvfuncs.writefunc(state, a, v, RV_MEM_WORD)
#define WRMEMD(a, v)   state->rvfuncs.writefunc(state, a, v, RV_MEM_DWORD)
#define WRMEMQ(a, v)   state->rvfuncs.writefunc(state, a, v, RV_MEM_QWORD)

#define GPR(x)         state->regs[x]
#define FPR(x)         state->fregs[x]
#define CSR(x)         state->cregs[x]

struct rvstate {
    unsigned long regs[RV_REGS_COUNT]; /* CPU GP Registers */
    double fregs[RV_FREGS_COUNT]; /* CPU FP Registers */
    unsigned long cregs[RV_CREGS_COUNT]; /* CPU CSR Registers */
    struct {
        rvreadmemfunc readfunc;
        rvwritememfunc writefunc;
    } rvfuncs;
};

typedef unsigned int   rvinstr;

typedef unsigned long  (*rvreadmemfunc)(struct rvstate *state, unsigned long address, int size);
typedef void           (*rvwritememfunc)(struct rvstate *state, unsigned long address, unsigned long value, int size);

#endif /* !_RVCPU_! */