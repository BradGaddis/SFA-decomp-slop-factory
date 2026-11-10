#include "types.h"

__declspec(section ".data") extern M2C_UNK gTRKCPUState;
extern M2C_UNK gTRKExceptionStatus_8029840C;

typedef struct {
    s32 w0;
    s32 w1;
    s32 w2;
    s32 w3;
} TRKStatus;

u32 fn_801ECFFC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, s32 arg4) {
    TRKStatus saved;
    s32 temp_r7;
    s32 temp_r8;
    u32 temp_r3;
    u32 var_r30;

    saved = *(TRKStatus *) &gTRKExceptionStatus_8029840C;
    M2C_FIELD(&gTRKExceptionStatus_8029840C, u8 *, 0xD) = 0U;
    temp_r3 = TRKTargetTranslate((s32) arg1);
    var_r30 = fn_801ED148(temp_r3, M2C_FIELD(arg2, M2C_UNK *, 0), arg4 == 0);
    if (var_r30 != 0) {
        M2C_FIELD(arg2, M2C_UNK *, 0) = 0U;
    } else {
        temp_r8 = fn_801EB860();
        temp_r7 = temp_r8 | (M2C_FIELD(&gTRKCPUState, s32 *, 0x1F8) & 0x10);
        if (arg4 != 0) {
            TRK_ppc_memcpy((void *) arg0, (void *) temp_r3, (s32) M2C_FIELD(arg2, M2C_UNK *, 0), temp_r8, temp_r7);
        } else {
            TRK_ppc_memcpy((void *) temp_r3, (void *) arg0, (s32) M2C_FIELD(arg2, M2C_UNK *, 0), temp_r7, temp_r8);
            TRK_flush_cache((s32) temp_r3, (s32) M2C_FIELD(arg2, M2C_UNK *, 0));
            if (arg1 != temp_r3) {
                TRK_flush_cache((s32) arg1, (s32) M2C_FIELD(arg2, M2C_UNK *, 0));
            }
        }
    }
    if ((u8) M2C_FIELD(&gTRKExceptionStatus_8029840C, u8 *, 0xD) != 0) {
        var_r30 = 0x702;
        M2C_FIELD(arg2, M2C_UNK *, 0) = 0U;
    }
    *(TRKStatus *) &gTRKExceptionStatus_8029840C = saved;
    return var_r30;
}
