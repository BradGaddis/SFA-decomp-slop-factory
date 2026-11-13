#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80016388(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80016560(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80070CBC(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80071868();

extern "C" u32 saved_reg_lr;

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" void *lbl_80385DD0;
extern "C" u32 lbl_80385E3C;

extern "C" u32 fn_80072658(u32 arg0) {
    s16 temp_r0;
    s16 temp_r3;
    s16 var_r28;
    s32 temp_r29;
    s32 var_r0;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    u32 temp_r0_2;
    u32 var_r3;
    void *temp_r30;
    u32 b0;

    u32 saved_reg_r28;
    var_r28 = saved_reg_r28;
    var_r3 = arg0;
    temp_r30 = lbl_80385DD0;
    temp_r29 = M2C_FIELD(var_r3, s32 *, 0x10);
    if (temp_r30 != NULL) {
        temp_r0 = M2C_FIELD(var_r3, s16 *, 0x38);
        switch (temp_r0) {                          /* irregular */
        case 1:
            fn_80016560(3U, 0U, -0xF71U);
            var_r28 = M2C_FIELD((M2C_FIELD(temp_r30, s32 *, 0) + (M2C_FIELD(var_r3, s16 *, 0x3A) * 8)), s16 *, 6);
            break;
        case 2:
            fn_80016560(3U, 0U, -0x100U);
            var_r28 = M2C_FIELD((M2C_FIELD(temp_r30, s32 *, 4) + (M2C_FIELD(var_r3, s16 *, 0x3A) * 0x18)), s16 *, 6);
            break;
        case 3:
            fn_80016560(3U, 0U, -0x10U);
            temp_r3 = M2C_FIELD(var_r3, s16 *, 0x3A);
            temp_r0_2 = M2C_FIELD((temp_r29 + (temp_r3 * 4)), u32 *, 0x3C);
            var_r28 = M2C_FIELD((M2C_FIELD(temp_r30, s32 *, 8) + (temp_r3 * 0x30)), s16 *, 8);
            if (temp_r0_2 != 0U) {
                lbl_80385E3C = temp_r0_2;
            } else {
                fn_80071868();
            }
            break;
        default:
            fn_80016560(3U, 0U, -0x1000U);
            break;
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 8) {
            var_r5 = 2;
            var_r4 = 4;
        } else {
            var_r5 = 1;
            var_r4 = 3;
        }
        var_r0 = 0x200;
        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) <= var_r5) {
            var_r0 = 0x100;
        }
        var_r6 = var_r0;
        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) >= var_r4) {
            var_r6 = var_r0 | 0x40;
        }
        if (!(var_r28 & var_r6)) {
            fn_80070CBC((u32) M2C_FIELD(var_r3, s16 *, 0x38), (u32) M2C_FIELD(var_r3, s16 *, 0x3A));
        }
        var_r3 = fn_80016388(3U, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    }
}
