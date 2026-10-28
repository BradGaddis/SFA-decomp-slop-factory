#include "types.h"

u8 ErrorCode2Num_8013F51C(s32);                     /* extern */
void *__OSLockSramEx();                             /* extern */
u32 __OSUnlockSramEx(M2C_UNK);                      /* extern */

u32 __DVDStoreErrorCode(u32 arg0) {
    u8 var_r31;
    u32 temp_r0;
    u32 var_r31_2;
    u8 temp_r3;

    temp_r0 = arg0 + 0xFEDD0000;
    if (temp_r0 == 0x4567U) {
        var_r31 = 0xFF;
    } else if (temp_r0 == 0x4568U) {
        var_r31 = 0xFE;
    } else {
        var_r31_2 = arg0 >> 0x18U;
        temp_r3 = ErrorCode2Num_8013F51C(arg0 & 0xFFFFFF);
        if (var_r31_2 >= 6U) {
            var_r31_2 = 6;
        }
        var_r31 = temp_r3 + (var_r31_2 * 0x1E);
    }
    M2C_FIELD(__OSLockSramEx(), s8 *, 0x24) = var_r31;
    return __OSUnlockSramEx(1);
}
