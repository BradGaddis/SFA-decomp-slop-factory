#include "types.h"

M2C_UNK fn_800EB088(s32, u8, M2C_UNK, M2C_UNK);     /* extern */

s32 fn_80104904(void *__restrict arg0, void *__restrict arg1, s32 arg2) {
    fn_800EB088(arg2 + 8, M2C_FIELD(arg1, u8 *, 0x2A), 5, 0);
    M2C_FIELD(arg0, s32 *, 0x1C0) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C0) + 1);
    return 0;
}
