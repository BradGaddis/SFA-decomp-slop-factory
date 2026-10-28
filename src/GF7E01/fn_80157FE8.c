#include "types.h"

extern void *__peReg;

u32 fn_80157FE8(u32 arg0, u32 arg1) {
    M2C_FIELD(__peReg, s16 *, 6) = (s16) (((u8) arg1 & ~0xFFFFFF00) | (arg0 << 8));
    return arg0;
}
