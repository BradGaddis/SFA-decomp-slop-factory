#include "types.h"
u32 fn_8019C298(u32 arg0, u32 arg1, u32 arg2) {
    if (M2C_FIELD(arg0, s16 *, 0x98) == 0) {
        M2C_FIELD(arg0, u32 *, 0x48) = arg1;
        M2C_FIELD(arg0, s32 *, 0x4C) = (s32) ((s32) arg2 / (s8) M2C_FIELD(arg0, u8 *, 0xF));
        M2C_FIELD(arg0, s32 *, 0x74) = 0;
    } else {
        M2C_FIELD(arg0, u32 *, 0x48) = arg1;
        M2C_FIELD(arg0, s32 *, 0x4C) = (s32) ((s32) arg2 / (s32) (((s8) M2C_FIELD(arg0, u8 *, 0xD) / 8) * (s8) M2C_FIELD(arg0, u8 *, 0xE)));
        M2C_FIELD(arg0, s32 *, 0x74) = 0;
    }
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0;
    M2C_FIELD(arg0, s32 *, 0xEC) = 0;
    M2C_FIELD(arg0, s32 *, 0xE8) = 0;
    return arg0;
}
