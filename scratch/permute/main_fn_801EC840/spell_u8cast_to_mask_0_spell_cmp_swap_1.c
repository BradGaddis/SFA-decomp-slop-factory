#include "types.h"

__declspec(section ".data") extern M2C_UNK gTRKCPUState;
extern M2C_UNK gTRKExceptionStatus_8029840C;
__declspec(section ".data") extern M2C_UNK gTRKRestoreFlags;

void fn_801EC840(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r6;
    u32 temp_r0;
    u8 *temp_r4;
    void *temp_r6_2;

    if (arg1 <= 0x60U) {
        goto block_2;
    }
    return;
block_2:
    M2C_FIELD(&gTRKExceptionStatus_8029840C, u8 *, 0xD) = 0U;
    sp8 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0);
    spC = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 4);
    sp10 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 8);
    sp14 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0xC);
    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
    if (arg1 < arg0) {
        goto block_12;
    }
    temp_r0 = (arg1 - arg0) + 1;
    temp_r6 = temp_r0 * 4;
    M2C_FIELD(arg3, u8 ***, 0) = (unsigned char **) ((s32) (M2C_FIELD(arg3, M2C_UNK *, 0) + temp_r6));
    temp_r4 = (u8 *)&gTRKCPUState + (arg0 * 4) + 0x1A8;
    if ((s32) arg4 == 0) {
        goto block_5;
    }
    fn_801E94B4(arg2, (u32) temp_r4, temp_r0);
    goto block_12;
block_5:
    if (temp_r4 > (void *) ((u8 *)&gTRKCPUState + 0x1EC)) {
        goto block_8;
    }
    if ((void *) (temp_r4 + (temp_r6 - 4)) < (void *) ((u8 *)&gTRKCPUState + 0x1E8)) {
        goto block_8;
    }
    M2C_FIELD(&gTRKRestoreFlags, s8 *, 0) = 1;
block_8:
    temp_r6_2 = (u8 *)&gTRKCPUState + 0x278;
    if (temp_r4 > temp_r6_2) {
        goto block_11;
    }
    if ((void *) (temp_r4 + ((temp_r0 * 4) - 4)) < temp_r6_2) {
        goto block_11;
    }
    M2C_FIELD(&gTRKRestoreFlags, s8 *, 1) = 1;
block_11:
    fn_801E9244(arg2, (u32) temp_r4, temp_r0);
block_12:
    if ((M2C_FIELD & 0xFF)(&gTRKExceptionStatus_8029840C, u8 *, 0xD) == 0) {
        goto block_14;
    }
    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
block_14:
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0) = sp8;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 4) = spC;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 8) = sp10;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0xC) = sp14;
    return;
}
