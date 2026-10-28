#include "types.h"

extern void fn_801AB624(void);
extern void fn_801AB594(void);

void fn_801A1ADC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    fn_801AB624();
    M2C_FIELD(arg0, u32 *, 0xC) = arg3;
    M2C_FIELD(arg0, s32 *, 0x10) = arg4 << 0xB;
    M2C_FIELD(arg0, u32 *, 0x14) = arg4;
    M2C_FIELD(arg0, u32 *, 0x50) = arg1;
    M2C_FIELD(arg0, u32 *, 0x54) = arg2;
    M2C_FIELD(arg0, s8 *, 0x45) = 1;
    fn_801AB594();
}
