#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK gTRKCPUState;
extern M2C_UNK gTRKExceptionStatus_8029840C;

u32 fn_801ECFFC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r7;
    s32 temp_r8;
    u32 temp_r3;
    u32 var_r30;

    sp8 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0);
    spC = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 4);
    sp10 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 8);
    sp14 = M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0xC);
    M2C_FIELD(&gTRKExceptionStatus_8029840C, u8 *, 0xD) = 0U;
    temp_r3 = TRKTargetTranslate((s32) arg1);
    var_r30 = fn_801ED148(temp_r3, M2C_FIELD(arg2, M2C_UNK *, 0), arg4 == 0);
    if (var_r30 == 0) {
        goto block_2;
    }
    M2C_FIELD(arg2, M2C_UNK *, 0) = 0U;
    goto block_6;
block_2:
    temp_r8 = fn_801EB860();
    temp_r7 = temp_r8 | (M2C_FIELD(&gTRKCPUState, s32 *, 0x1F8) & 0x10);
    if ((s32) arg4 == 0) {
        goto block_4;
    }
    TRK_ppc_memcpy((void *) arg0, (void *) temp_r3, (s32) M2C_FIELD(arg2, M2C_UNK *, 0), temp_r8, temp_r7);
    goto block_6;
block_4:
    TRK_ppc_memcpy((void *) temp_r3, (void *) arg0, (s32) M2C_FIELD(arg2, M2C_UNK *, 0), temp_r7, temp_r8);
    TRK_flush_cache((s32) temp_r3, (s32) M2C_FIELD(arg2, M2C_UNK *, 0));
    if (arg1 == temp_r3) {
        goto block_6;
    }
    TRK_flush_cache((s32) arg1, (s32) M2C_FIELD(arg2, M2C_UNK *, 0));
block_6:
    if ((u8) M2C_FIELD(&gTRKExceptionStatus_8029840C, u8 *, 0xD) == 0) {
        goto block_8;
    }
    var_r30 = 0x702;
    M2C_FIELD(arg2, M2C_UNK *, 0) = 0U;
block_8:
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0) = sp8;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 4) = spC;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 8) = sp10;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, s32 *, 0xC) = sp14;
    return var_r30;
}
