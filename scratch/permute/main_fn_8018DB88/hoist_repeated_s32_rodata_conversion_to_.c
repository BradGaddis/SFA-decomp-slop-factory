#include "types.h"

u64 fn_80192CCC(M2C_UNK);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80328460;
extern s32 lbl_80386B30;

u32 fn_8018DB88(u32 arg0) {
    M2C_UNK *var_r30;
    M2C_UNK *var_r3;
    s32 temp_r30;
    u32 temp_ret;
    u32 temp_r31;
    s32 var_r29;
    u32 var_r4;
    void *__restrict var_r4_2;
    u32 b0;

    if ((s32) arg0 == -1) {
        var_r3 = &lbl_80328460;
        var_r29 = 0;
        var_r30 = &lbl_80328460;
loop_7:
        if (var_r29 < a = (s32) lbl_80386B30;   /* once, before the first call that uses it */) {
            temp_ret = OSDisableInterrupts((u32) var_r3);
            var_r4 = (u32) (u64) temp_ret;
            M2C_FIELD(var_r30, s16 *, 0x10) = 5;
            if ((u32) M2C_FIELD(var_r30, u32 *, 0x4C) != 0U) {
                var_r4 = (u32) fn_80192CCC(-0x3AC);
            }
            if ((u32) M2C_FIELD(var_r30, u32 *, 0x50) != 0U) {
                var_r4 = (u32) fn_80192CCC(-0x3AC);
            }
            var_r3 = (int *)(OSRestoreInterrupts(temp_ret, var_r4, M2C_ERROR(/* Read from unset register $r5 */)));
            var_r30 += 0x114;
            var_r29 += 1;
            goto loop_7;
        }
    } else {
        temp_r30 = arg0 * 0x114;
        temp_r31 = OSDisableInterrupts(arg0);
        var_r4_2 = (u8 *)&lbl_80328460 + temp_r30;
        M2C_FIELD(var_r4_2, s16 *, 0x10) = 5;
        if ((u32) M2C_FIELD(var_r4_2, u32 *, 0x4C) != 0U) {
            var_r4_2 = (void *) (u32) fn_80192CCC(-0x3AC);
        }
        if ((u32) M2C_FIELD(((u8 *)&lbl_80328460 + temp_r30), u32 *, 0x50) != 0U) {
            var_r4_2 = (void *) (u32) fn_80192CCC(-0x3AC);
        }
        OSRestoreInterrupts(temp_r31, (u32) var_r4_2, M2C_ERROR(/* Read from unset register $r5 */));
    }
    return 0U;
}
