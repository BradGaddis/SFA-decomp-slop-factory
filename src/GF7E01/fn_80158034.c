#include "types.h"

extern void *volatile __peReg;

#define SET_FIELD(reg, size, shift, val)                                     \
    ((reg) = ((u32)__rlwimi((u32)(reg), (val), (shift), 32 - (shift) - (size), \
                            31 - (shift))))

void fn_80158034(s32 type, s32 a, s32 b, s32 c) {
    u32 reg;

    reg = *(u16 *)((u8 *)__peReg + 2);
    SET_FIELD(reg, 1, 0, (type == 1 || type == 3));
    SET_FIELD(reg, 1, 11, (type == 3));
    SET_FIELD(reg, 1, 1, (type == 2));
    SET_FIELD(reg, 4, 12, c);
    SET_FIELD(reg, 3, 8, a);
    SET_FIELD(reg, 3, 5, b);
    SET_FIELD(reg, 8, 24, 0x41);
    *(u16 *)((u8 *)__peReg + 2) = reg;
}
