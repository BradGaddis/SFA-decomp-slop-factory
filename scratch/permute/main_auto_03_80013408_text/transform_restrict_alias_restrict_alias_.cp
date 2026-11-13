#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 saved_reg_lr;

void fn_80013408(void * __restrict arg0, void const * __restrict arg1) {
    void *self = arg0;
    M2C_FIELD(self, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(self, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(self, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(self, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(self, f32 *, 0x10) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(self, f32 *, 0x14) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(self, f32 *, 0x18) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(self, f32 *, 0x1C) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(self, f32 *, 0x20) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
}

u32 fn_80013454(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 temp_f1;

    ((s32)0);
    temp_f1 = M2C_FIELD(((u8 *)0), f32 *, 8);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 8) = (f32) (M2C_FIELD(((u8 *)0), f32 *, 0x2C) + ((M2C_FIELD(((u8 *)0), f32 *, 8) * M2C_FIELD(((u8 *)0), f32 *, 0x20)) + ((M2C_FIELD(((u8 *)0), f32 *, 4) * M2C_FIELD(((u8 *)0), f32 *, 0x14)) + (*((u8 *)0) * temp_f1))));
    return M2C_BITWISE(u32, temp_f1);
}

u32 fn_800134B4(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    *((u8 *)0) = ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0xC) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x18) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x24) = (f32) ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 4) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x10) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x1C) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x28) = (f32) ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 8) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x14) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x20) = (f32) ((s32)0);
    ((s32)0);
    M2C_FIELD(((u8 *)0), f32 *, 0x2C) = (f32) ((s32)0);
    return M2C_BITWISE(u32, M2C_FIELD(((u8 *)0), f32 *, 8));
}
