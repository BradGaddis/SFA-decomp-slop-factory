#include "types.h"
extern u32 sp8;

M2C_UNK memset(s32 *(*)[], M2C_UNK, M2C_UNK);       /* extern */
__declspec(section ".data") extern f32 lbl_4_rodata_118;
__declspec(section ".data") extern f32 lbl_4_rodata_120;
extern f32 lbl_80385B08;

void fn_4_2A68(u8 *arg0) {
    s32 **var_r29;
    s32 **var_r30;
    s32 **var_r3_2;
    s32 *temp_r4;
    s32 *var_r26;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r28;
    s32 var_r29_2;
    s32 var_r31;
    s32 var_r4;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;
    u16 temp_r25;
    u32 *var_r25;
    u32 *var_r3;
    void *temp_r5;
    u8 *var_r31_2;
    u8 *var_r3_3;

    var_r28 = 0;
    memset((s32 *(*)[]) &sp8[0], 0, 0x30);
    var_r30 = &sp8[0];
    var_r26 = M2C_FIELD(arg0, s32 **, 0x18);
    temp_r25 = M2C_FIELD(arg0, u16 *, 8);
    var_r29 = var_r30;
    var_r31 = 0;
loop_5:
    if (var_r31 < (s32) temp_r25) {
        if (!(M2C_FIELD(var_r26, u8 *, 5) & 0x10) || (fn_8003AE70(var_r26) == 0) || (var_r28 += 1, *var_r29 = var_r26, var_r29 += 4, ((var_r28 < 0xC) != 0))) {
            fn_8003C9F8(var_r26);
            var_r26 = M2C_ERROR(/* Read from unset register $r3 */);
            var_r31 += 1;
            goto loop_5;
        }
    }
    var_r29_2 = 0;
    var_r31_2 = arg0;
    do {
        var_r3 = M2C_FIELD(var_r31_2, u32 **, 0x38);
        if ((var_r3 != NULL) && ((u32) *var_r3 == (u32) M2C_FIELD(var_r31_2, u32 *, 0x3C))) {

        } else {
            var_r3 = NULL;
        }
        var_r25 = var_r3;
        if (var_r3 != NULL) {
            if (fn_8003AE70(var_r3) != 0) {
                var_r3_2 = var_r30;
                var_r4 = 0;
                var_ctr = var_r28;
                if (var_r28 > 0) {
loop_14:
                    if ((s32 *) *var_r3_2 == var_r25) {
                        (&sp8[0])[var_r4] = NULL;
                    } else {
                        var_r3_2 += 4;
                        var_r4 += 1;
                        var_ctr -= 1;
                        if (var_ctr != 0) {
                            goto loop_14;
                        }
                    }
                }
                M2C_FIELD(var_r31_2, f32 *, 0x40) = (f32) (M2C_FIELD(var_r31_2, f32 *, 0x40) - lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(var_r31_2, f32 *, 0x40) == lbl_4_rodata_118) {
                    M2C_FIELD(var_r25, s8 *, 0xF9) = 1;
                    var_r25 = NULL;
                }
            } else {
                var_r25 = NULL;
            }
        }
        if (var_r25 == NULL) {
            M2C_FIELD(var_r31_2, u32 **, 0x38) = NULL;
        }
        var_r29_2 += 1;
        var_r31_2 += 0xC;
    } while (var_r29_2 < 8);
    var_r7 = 0;
    var_r6 = 0;
loop_33:
    if (var_r6 < var_r28) {
        temp_r4 = *var_r30;
        if (temp_r4 != NULL) {
            var_r8 = var_r7;
            var_r3_3 = arg0 + (var_r7 * 0xC);
            var_ctr_2 = 8 - var_r7;
            if (var_r7 < 8) {
loop_27:
                if ((u32) M2C_FIELD(var_r3_3, u32 *, 0x38) == 0U) {
                    temp_r5 = arg0 + (var_r8 * 0xC);
                    M2C_FIELD(temp_r5, s32 **, 0x38) = temp_r4;
                    if (temp_r4 != NULL) {
                        M2C_FIELD(temp_r5, s32 *, 0x3C) = (s32) *temp_r4;
                    }
                    var_r7 = var_r8 + 1;
                    M2C_FIELD(temp_r5, f32 *, 0x40) = (f32) lbl_4_rodata_120;
                } else {
                    var_r3_3 += 0xC;
                    var_r8 += 1;
                    var_ctr_2 -= 1;
                    if (var_ctr_2 != 0) {
                        goto loop_27;
                    }
                }
            }
        }
        var_r30 += 4;
        var_r6 += 1;
        goto loop_33;
    }
}
