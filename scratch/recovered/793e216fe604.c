#include "types.h"
extern u32 saved_reg_lr;

u64 fn_80192CCC();                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80328460;
extern volatile s32 lbl_80386B30;
extern const f32 lbl_8038B038;

u32 fn_8018E1B8(u32 arg0, u32 arg1) {
    u8 *temp_r5;
    M2C_UNK *var_r23_2;
    M2C_UNK *var_r31;
    u32 temp_ret_2;
    M2C_UNK *var_r4_6;
    f32 temp_f31;
    s32 temp_r0_3;
    s32 temp_r30_2;
    s32 temp_ret_4;
    s32 var_r24;
    s32 var_r25;
    s32 var_r28;
    u16 *temp_r30;
    u16 temp_r0;
    u32 temp_r0_2;
    u32 temp_r23;
    u32 temp_r3;
    u32 temp_ret_3;
    M2C_UNK *var_r3_2;
    u32 temp_ret;
    u32 temp_ret_5;
    u32 var_r4;
    u32 var_r4_2;
    u32 var_r4_3;
    u32 var_r4_4;
    void *__restrict temp_r29;
    void *__restrict temp_r3_2;
    M2C_UNK *var_r23;
    u8 *var_r3;
    void *__restrict var_r4_5;
    void *__restrict var_r5;

    if ((s32) arg0 == -1) {
        var_r31 = &lbl_80328460;
        var_r28 = 0;
  temp_r30 = (unsigned short *)(var_r3 + 0x10);
         var_r3 = (u8 *)&lbl_80328460 + (arg0 * 0x114);
        temp_f31 = lbl_8038B038 * (f32) arg1;
loop_23:
        if (var_r28 < (s32) lbl_80386B30) {
            if ((u16) M2C_FIELD(var_r31, u16 *, 0x10) != 2) {
                if (var_r28 == -1) {
                    var_r23 = &lbl_80328460;
                    var_r24 = 0;
loop_10:
                    if (var_r24 < (s32) lbl_80386B30) {
                        temp_ret = OSDisableInterrupts((u32) var_r3);
                        var_r4 = (u32) (u64) temp_ret;
                        M2C_FIELD(var_r23, s16 *, 0x10) = 5;
                        if ((u32) M2C_FIELD(var_r23, u32 *, 0x4C) != 0U) {
                            var_r4 = (u32) fn_80192CCC(-0x3ACU);
                        }
                        if ((u32) M2C_FIELD(var_r23, u32 *, 0x50) != 0U) {
                            var_r4 = (u32) fn_80192CCC(-0x3ACU);
                        }
                        var_r3 = (unsigned char *)(OSRestoreInterrupts(temp_ret, var_r4, M2C_ERROR(/* Read from unset register $r5 */)));
                        var_r23 += 0x114;
                        var_r24 += 1;
                        goto loop_10;
                    }
                } else {
                    temp_ret_2 = OSDisableInterrupts((u32) var_r3);
                    var_r4_2 = (u32) (u64) temp_ret_2;
                    M2C_FIELD(var_r31, u16 *, 0x10) = 5U;
                    if ((void *) M2C_FIELD(var_r31, void **, 0x4C) != NULL) {
                        var_r4_2 = (u32) fn_80192CCC(-0x3ACU);
                    }
                    if ((u32) M2C_FIELD(var_r31, u32 *, 0x50) != 0U) {
                        var_r4_2 = (u32) fn_80192CCC(-0x3ACU);
                    }
                    var_r3 = (unsigned char *)(OSRestoreInterrupts(temp_ret_2, var_r4_2, M2C_ERROR(/* Read from unset register $r5 */)));
                }
            }
            if (((u16) M2C_FIELD(var_r31, u16 *, 0x10) == 3) || ((u16) *temp_r30 == 4)) {
                temp_ret_3 = OSDisableInterrupts((u32) var_r3);
                var_r4_3 = (u32) (u64) temp_ret_3;
                if ((void *) M2C_FIELD(var_r31, void **, 0x4C) != NULL) {
                    M2C_FIELD(var_r31, u32 *, 0x18) = arg1;
                    temp_ret_4 = fn_80192D24(M2C_FIELD(var_r31, void **, 0x4C));
                    var_r4_3 = (u32) (u64) temp_ret_4;
                    M2C_FIELD(var_r31, f32 *, 0xCC) = (f32) ((f32) (temp_ret_4 + 0x3AC) / temp_f31);
                    M2C_FIELD(var_r31, f32 *, 0xC8) = (f32) M2C_FIELD(var_r31, f32 *, 0xCC);
                }
                var_r3 = (unsigned char *)(OSRestoreInterrupts(temp_ret_3, var_r4_3, M2C_ERROR(/* Read from unset register $r5 */)));
            }
            var_r31 += 0x114;
            var_r28 += 1;
            goto loop_23;
        }
        goto block_48;
    }
    temp_r30_2 = arg0 * 0x114;
    temp_r29 = (u8 *)&lbl_80328460 + temp_r30_2;
    temp_r0 = M2C_FIELD(temp_r29, u16 *, 0x10);
    switch (temp_r0) {                              /* irregular */
    case 2:
    case 1:
        if ((s32) arg0 == -1) {
            var_r3_2 = &lbl_80328460;
            var_r25 = 0;
            var_r23_2 = &lbl_80328460;
loop_34:
            if (var_r25 < (s32) lbl_80386B30) {
                temp_ret_5 = OSDisableInterrupts((u32) var_r3_2);
                var_r4_4 = (u32) (u64) temp_ret_5;
                M2C_FIELD(var_r23_2, s16 *, 0x10) = 5;
                if ((u32) M2C_FIELD(var_r23_2, u32 *, 0x4C) != 0U) {
                    var_r4_4 = (u32) fn_80192CCC(-0x3ACU);
                }
                if ((u32) M2C_FIELD(var_r23_2, u32 *, 0x50) != 0U) {
                    var_r4_4 = (u32) fn_80192CCC(-0x3ACU);
                }
                var_r3_2 = (int *)(OSRestoreInterrupts(temp_ret_5, var_r4_4, M2C_ERROR(/* Read from unset register $r5 */)));
                var_r23_2 += 0x114;
                var_r25 += 1;
                goto loop_34;
            }
        } else {
            temp_r3 = OSDisableInterrupts(arg0);
            M2C_FIELD(temp_r29, u16 *, 0x10) = 5U;
            var_r4_5 = (u8 *)&lbl_80328460 + temp_r30_2;
            temp_r0_2 = M2C_FIELD(var_r4_5, u32 *, 0x4C);
            if (temp_r0_2 != 0U) {
                var_r4_5 = (void *) (u32) fn_80192CCC(temp_r0_2, -0x3AC);
            }
            if ((u32) M2C_FIELD(((u8 *)&lbl_80328460 + temp_r30_2), u32 *, 0x50) != 0U) {
                var_r4_5 = (void *) (u32) fn_80192CCC(-0x3ACU);
            }
            OSRestoreInterrupts(temp_r3, (u32) var_r4_5, M2C_ERROR(/* Read from unset register $r5 */));
        }
        M2C_FIELD(temp_r29, u16 *, 0x10) = 0U;
        return 0x8000000CU;
    case 3:
    case 4:
        temp_r23 = OSDisableInterrupts(arg0);
        var_r4_6 = &lbl_80328460;
        temp_r5 = (u8 *)&lbl_80328460 + temp_r30_2;
        var_r5 = temp_r5 + 0x4C;
        if ((void *) M2C_FIELD(temp_r5, void **, 0x4C) != NULL) {
            M2C_FIELD(((u8 *)&lbl_80328460 + temp_r30_2), u32 *, 0x18) = arg1;
            var_r4_6 = (M2C_UNK *)0x43300000;
            /* add `extern f32 fn_80192D24(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r0_3 = fn_80192D24(M2C_FIELD(temp_r5, void **, 0x4C)) + 0x3AC;
            var_r5 = (void *) (temp_r0_3 ^ 0x80000000);
            temp_r3_2 = (u8 *)&lbl_80328460 + temp_r30_2;
            M2C_FIELD(temp_r3_2, f32 *, 0xCC) = (f32) ((f32) temp_r0_3 / (lbl_8038B038 * (f32) arg1));
            M2C_FIELD(temp_r3_2, f32 *, 0xC8) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0xCC);
        }
        OSRestoreInterrupts(temp_r23, (u32) var_r4_6, (u32) var_r5);
block_48:
        return 0U;
    default:
        return 0x8000000CU;
    }
}
