#include "types.h"


extern "C" {
__declspec(section ".data") extern M2C_UNK lbl_8021D2C8;

u32 fn_800138A0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s16 spC;
        return temp_r3;
    s16 sp8;
    u32 temp_r3;

    sp8 = -M2C_FIELD(arg1, s16 *, 0);
    spA = -M2C_FIELD(arg1, s16 *, 2);
    spC = -M2C_FIELD(arg1, s16 *, 4);
    if (arg3 != 0) {
        temp_r3 = *((u8 *)&lbl_8021D2C8 + ((4 * arg2) & 0x1C))(&sp8, arg3);
        M2C_FIELD(arg0, f32 *, 0x24) = (f32) -((M2C_FIELD(arg3, f32 *, 8) * M2C_FIELD(arg0, f32 *, 0x18)) + ((M2C_FIELD(arg3, f32 *, 0) * M2C_FIELD(arg0, f32 *, 0)) + (M2C_FIELD(arg3, f32 *, 4) * M2C_FIELD(arg0, f32 *, 0xC))));
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) -((M2C_FIELD(arg3, f32 *, 8) * M2C_FIELD(arg0, f32 *, 0x1C)) + ((M2C_FIELD(arg3, f32 *, 0) * M2C_FIELD(arg0, f32 *, 4)) + (M2C_FIELD(arg3, f32 *, 4) * M2C_FIELD(arg0, f32 *, 0x10))));
        M2C_FIELD(arg0, f32 *, 0x2C) = (f32) -((M2C_FIELD(arg3, f32 *, 8) * M2C_FIELD(arg0, f32 *, 0x20)) + ((M2C_FIELD(arg3, f32 *, 0) * M2C_FIELD(arg0, f32 *, 8)) + (M2C_FIELD(arg3, f32 *, 4) * M2C_FIELD(arg0, f32 *, 0x14))));
    s16 spA;
    }
    return *((u8 *)&lbl_8021D2C8 + ((arg2 * 4) & 0x1C))(&sp8, 0);
}
}
