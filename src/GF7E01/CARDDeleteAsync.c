#include "types.h"

M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */

extern void fn_8014E7DC(void);
extern u32 DeleteCallback(u32, u32, u32);
u32 CARDDeleteAsync(u32 arg0, u32 arg1, u32 arg2) {
    u32 sp18;
    s32 sp14;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    u32 var_r0;
    u32 var_r5;
    u8 *temp_r3_4;

    temp_r3_3 = __CARDGetControlBlock(arg0, (u32) &sp18, arg2);
    if (temp_r3_3 < 0) {
        return (u32) temp_r3_3;
    }
    temp_r3_2 = fn_80153D58(sp18, arg1, (u32) &sp14);
    if (temp_r3_2 < 0) {
        return __CARDPutControlBlock(sp18, (u32) temp_r3_2);
    }
    if (fn_80154018(sp18, (u32) sp14) != 0) {
        return __CARDPutControlBlock(sp18, -1U);
    }
    temp_r3_4 = (u8 *) fn_801515F4((void *) sp18) + (sp14 << 6);
    M2C_FIELD(sp18, u16 *, 0xBE) = (u16) M2C_FIELD(temp_r3_4, u16 *, 0x36);
    memset(temp_r3_4, 0xFF, 0x40);
    if (arg2 != 0) {
        var_r0 = arg2;
    } else {
        var_r0 = (u32) fn_8014E7DC;
    }
    var_r5 = sp18;
    M2C_FIELD(var_r5, u32 *, 0xD0) = var_r0;
    temp_r3 = fn_80151794(arg0, (u32) DeleteCallback, var_r5);
    if (temp_r3 < 0) {
        __CARDPutControlBlock(sp18, (u32) temp_r3);
    }
    return (u32) temp_r3;
}
