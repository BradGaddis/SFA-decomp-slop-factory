#include "types.h"

__declspec(section ".data") extern M2C_UNK gTRKCPUState;
extern M2C_UNK gTRKExceptionStatus_8029840C;

u32 fn_801ECEBC(u32 arg0, u32 arg1, u32 arg2, u32 * __restrict arg3, u32 arg4) {
    u32 *self = arg3;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    u32 temp_r12;
    u32 var_r3;
    void *temp_r4;

    if ((arg1 > 0x24U) != 0) {
        return 0x701U;
    }
    temp_r12 = (arg1 - arg0) + 1;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, u8 *, 0xD) = 0U;
    sp8 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0);
    temp_r4 = (u8 *)&gTRKCPUState + (arg0 * 4);
    spC = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 4);
    sp10 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 8);
    sp14 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0xC);
    *self = (s32) (temp_r12 * 4);
    if ((s32) arg4 != 0) {
        var_r3 = fn_801E94B4(arg2, (u32) temp_r4, temp_r12);
    } else {
        var_r3 = fn_801E9244(arg2, (u32) temp_r4, temp_r12);
    }
    if ((u8) M2C_FIELD(&gTRKExceptionStatus_8029840C, u8 *, 0xD) != 0) {
        var_r3 = 0x702;
        *self = 0;
    }
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0) = sp8;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 4) = spC;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 8) = sp10;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0xC) = sp14;
    return var_r3;
}
