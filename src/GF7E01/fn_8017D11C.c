#include "types.h"

extern s32 lbl_80386AC8;

void fn_8017D11C(u32 arg0) {
    fn_8017D228((void *) arg0);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) lbl_80386AC8;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = -1;
}
