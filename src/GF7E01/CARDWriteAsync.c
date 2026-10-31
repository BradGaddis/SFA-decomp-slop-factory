#include "types.h"
extern u32 fn_8012F134();
extern u32 fn_8014E7DC();
extern u32 fn_8014F764();
extern u32 __CARDPutControlBlock();
extern u32 fn_801515F4();
extern u32 fn_80153B30();
extern u32 __CARDSeek();
extern u32 fn_80154954();

u32 CARDWriteAsync(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    void *sp1C;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r4;
    u32 var_r0;

    temp_r3_3 = __CARDSeek(arg0, arg2, arg3, (u32) &sp1C);
    if (temp_r3_3 < 0) {
        return (u32) temp_r3_3;
    }
    temp_r4 = M2C_FIELD(sp1C, s32 *, 0xC) - 1;
    if ((arg3 & temp_r4) || (arg2 & temp_r4)) {
        return __CARDPutControlBlock((u32) sp1C, -0x80U);
    }
    temp_r4 = (u32) ((u8 *) fn_801515F4(sp1C) + (M2C_FIELD(arg0, s32 *, 4) << 6));
    temp_r3_2 = fn_80153B30((u32) sp1C, temp_r4);
    if (temp_r3_2 < 0) {
        return __CARDPutControlBlock((u32) sp1C, (u32) temp_r3_2);
    }
    fn_8012F134(arg1, arg2);
    if (arg4 != 0) {
        var_r0 = arg4;
    } else {
        var_r0 = (u32) fn_8014E7DC;
    }
    M2C_FIELD(sp1C, u32 *, 0xD0) = var_r0;
    M2C_FIELD(sp1C, u32 *, 0xB4) = arg1;
    temp_r3 = fn_8014F764(M2C_FIELD(arg0, u32 *, 0), M2C_FIELD(sp1C, s32 *, 0xC) * M2C_FIELD(arg0, u16 *, 0x10), (u32) fn_80154954);
    if (temp_r3 < 0) {
        __CARDPutControlBlock((u32) sp1C, (u32) temp_r3);
    }
    return (u32) temp_r3;
}
