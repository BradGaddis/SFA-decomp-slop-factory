#include "types.h"

u32 **fn_80024BF4(s32 *, u32);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
extern f32 lbl_80385CE8;
extern f32 lbl_80385CEC;
extern const f32 lbl_8038736C;
extern const f32 lbl_80387370;
extern const f64 lbl_80387378;
extern const f32 lbl_80387380;
extern f32 lbl_803873E8;

u32 fn_8003488C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK sp80;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp50;
    M2C_UNK sp40;
    M2C_UNK sp30;
    M2C_UNK sp20;
    M2C_UNK sp14;
    s32 sp10;
    f32 *temp_r30;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f31;
    s16 temp_r0;
    s16 temp_r19;
    s16 temp_r7_2;
    s16 var_r7;
    s16 var_r7_2;
    s16 var_r7_3;
    s16 var_r7_4;
    s32 temp_r11_2;
    s32 temp_r31;
    u16 temp_r3_2;
    u16 var_r6;
    u32 **temp_r3;
    u32 **temp_ret;
    u32 **var_r16;
    u32 *temp_r17;
    u32 *temp_r3_4;
    u32 *temp_r3_5;
    u32 temp_r22;
    u32 temp_ret_2;
    u32 var_r0;
    u32 var_r18;
    void *temp_r11;
    u8 temp_r7;
    u32 var_r4;
    void *temp_r29;
    void *temp_r3_3;
    u8 *temp_r8;
    u8 *temp_r8_2;
    void *temp_r8_3;
    u8 *temp_r9;
    u8 *temp_r9_2;

    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 saved_reg_f29;
    u32 sp48;
    u32 sp54;
    u32 sp58;
    u32 spB0;
    u32 saved_reg_lr;
    var_r4 = arg1;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x30) = (f64) saved_reg_f29;
    temp_r11 = M2C_ERROR(/* Read from unset register $r12 */);
    temp_r29 = M2C_FIELD(temp_r11, void **, 8);
    temp_r30 = M2C_FIELD(temp_r11, f32 **, 0xC);
    M2C_FIELD(temp_r29, f32 *, 0) = (f32) M2C_FIELD(arg7, f32 *, 0);
    temp_r31 = M2C_FIELD(temp_r11, s32 *, 0x10);
    temp_r22 = var_r4;
    M2C_FIELD(temp_r29, f32 *, 4) = (f32) M2C_FIELD(arg7, f32 *, 4);
    var_r18 = -1U;
    var_r6 = 0;
    M2C_FIELD(temp_r29, f32 *, 8) = (f32) M2C_FIELD(arg7, f32 *, 8);
    *temp_r30 = farg0;
    temp_r7 = M2C_FIELD(arg0, u8 *, 0xE6);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
        var_r6 = 0xF;
    } else if (temp_r7 < 4U) {
        var_r4 = (u32) M2C_FIELD(((u8 *)&lbl_802A2E54 + temp_r7), u8 *, 0x14);
        temp_r11_2 = M2C_FIELD(&lbl_802A2E54, u8 *, 0) & 1;
        if (temp_r11_2 != 0) {
            var_r7 = M2C_FIELD(&lbl_802A2B60, s16 *, 0x18);
        } else {
            var_r7 = M2C_FIELD(&lbl_802A2B60, s16 *, 0x1C);
        }
        if (((s32) var_r4 == (s32) M2C_FIELD(&lbl_802A2E54, u8 *, 0x14)) || (var_r7 <= 0)) {
            var_r6 = 1 << 0;
        }
        temp_r8 = (u8 *)&lbl_802A2B60 + 0x48;
        temp_r9 = (u8 *)&lbl_802A2E54 + 1;
        if (temp_r11_2 != 0) {
            var_r7_2 = M2C_FIELD(temp_r8, s16 *, 0x18);
        } else {
            var_r7_2 = M2C_FIELD(temp_r8, s16 *, 0x1C);
        }
        if (((s32) var_r4 == (s32) M2C_FIELD(temp_r9, u8 *, 0x14)) || (var_r7_2 <= 0)) {
            var_r6 |= 1 * 2;
        }
        temp_r8_2 = temp_r8 + 0x48;
        temp_r9_2 = temp_r9 + 1;
        if (temp_r11_2 != 0) {
            var_r7_3 = M2C_FIELD(temp_r8_2, s16 *, 0x18);
        } else {
            var_r7_3 = M2C_FIELD(temp_r8_2, s16 *, 0x1C);
        }
        if (((s32) var_r4 == (s32) M2C_FIELD(temp_r9_2, u8 *, 0x14)) || (var_r7_3 <= 0)) {
            var_r6 |= 1 * 4;
        }
        temp_r8_3 = temp_r8_2 + 0x48;
        if (temp_r11_2 != 0) {
            var_r7_4 = M2C_FIELD(temp_r8_3, s16 *, 0x18);
        } else {
            var_r7_4 = M2C_FIELD(temp_r8_3, s16 *, 0x1C);
        }
        if (((s32) var_r4 == (s32) M2C_FIELD((temp_r9_2 + 1), u8 *, 0x14)) || (var_r7_4 <= 0)) {
            var_r6 |= 1 * 8;
        }
    }
    sp10 = 0;
    var_f31 = lbl_80387380 + farg0;
    temp_r19 = -(s16) arg4;
    var_r16 = NULL;
    sp70 = M2C_FIELD(arg7, f32 *, 0);
    sp74 = (void *) ((void *) ((void *) ((void *) ((void *) ((void *) (M2C_FIELD(arg7, f32 *, 4)))))));
    sp78 = (void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) M2C_FIELD(arg7, f32 *, 8)))))))))))))));
loop_45:
    temp_ret = fn_80024BF4(&sp10, var_r4);
    temp_r3 = (float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) (temp_ret)))))))))))))));
    if ((float) (float) (float) (float) (float) (float) (float) (float) (float) (float) (float) (float) (float) (float) (float) temp_r3 != NULL) {
        var_r4 = (u32) M2C_FIELD(temp_r3, u32 **, 0);
        temp_r3_2 = (unsigned short) ((void *) M2C_FIELD(var_r4, u16 *, 0xC8));
        if ((temp_r3_2 & 0x7F0) && !(temp_r3_2 & var_r6) && (temp_r3_2 & 0x4000) && (arg0 != var_r4) && ((temp_r3_3 = (void *) M2C_FIELD(var_r4, void **, 0x10), ((temp_r3_3 == NULL) != 0)) || ((u8) M2C_FIELD(temp_r3_3, u8 *, 4) != 6) || (arg0 != temp_r3_3))) {
            sp60 = M2C_FIELD(temp_r3, f32 *, 0x40);
            sp64 = M2C_FIELD(temp_r3, f32 *, 0x44);
            sp68 = (float) (M2C_FIELD(temp_r3, f32 *, 0x48));
            temp_ret_2 = (float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) (fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))))))))))))))));
            temp_f1 = M2C_BITWISE(f32, temp_ret_2);
            var_r4 = (u32) (u64) temp_ret_2;
            if (!(temp_f1 > var_f31)) {
                fn_8002045C((u32) &sp60, (u32) &sp60);
                var_r4 = (u32) (u64) fn_8002045C((u32) &sp40, arg5);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (sp68 != sp48) {
                    var_r4 = temp_r19 ^ 0x80000000;
                    temp_r0 = (s16) (sp60 - (f32) (s16) arg2);
                    temp_r7_2 = (s16) (sp64 - (f32) (s16) arg3);
                    if (!((f32) temp_r0 < ((f32) temp_r19 * lbl_80385CE8)) && !((f32) temp_r0 > ((f32) (s16) arg4 * lbl_80385CE8)) && !((f32) temp_r7_2 < ((f32) temp_r19 * lbl_80385CEC)) && !((f32) temp_r7_2 > ((f32) (s16) arg4 * lbl_80385CEC)) && !(sp68 < lbl_80387370)) {
                        var_f31 = temp_f1;
                        sp70 = sp50;
                        sp74 = sp54;
                        sp78 = sp58;
                        temp_r3_4 = M2C_FIELD(temp_r3, u32 **, 0);
                        if (temp_r3_4 != NULL) {
                            var_r18 = *temp_r3_4;
                            var_r16 = temp_r3;
                        } else {
                            var_r18 = -1U;
                        }
                    }
                }
            }
        }
        goto loop_45;
    }
    if (var_r16 == NULL) {
        return -1U;
    }
    if (var_f31 > farg0) {
        return -1U;
    }
    temp_r3_5 = *var_r16;
    if (((u32) M2C_FIELD(temp_r3_5, u32 *, 0) == var_r18) && !(M2C_FIELD(temp_r3_5, u16 *, 0xC8) & 0x4000)) {
        return -1U;
    }
    fn_8015E904(&sp30, &sp70);
    temp_r17 = *var_r16;
    fn_8015E904(&sp14, &sp30);
    if (((u32 *) M2C_BITWISE(f32, fn_80061F84(arg5, (u32) &sp14, (u32) &sp80, arg0, 0x40U, lbl_8038736C, (unsigned int *) (unsigned int *) (unsigned int *) (unsigned int *) (unsigned int *) (unsigned int *) (unsigned int *) (unsigned int *) (unsigned int *) (unsigned int *) (unsigned int *) (unsigned int *) (unsigned int *) var_f31, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */))) > lbl_80387370) && (spB0 != temp_r17)) {
        var_r0 = 0U;
    } else {
        var_r0 = 1U;
    }
    if (var_r0 == 0U) {
        return -1U;
    }
    *temp_r30 = var_f31;
    temp_f1_2 = M2C_BITWISE(f32, fn_8015E904((void *) arg7, &sp70));
    M2C_FIELD(temp_r29, f32 *, 0) = (f32) M2C_FIELD(arg7, f32 *, 0);
    M2C_FIELD(temp_r29, f32 *, 4) = (f32) M2C_FIELD(arg7, f32 *, 4);
    M2C_FIELD(temp_r29, f32 *, 8) = (f32) M2C_FIELD(arg7, f32 *, 8);
    if (temp_r31 != 0) {
        if ((u32) M2C_FIELD(*var_r16, u32 *, 0) == var_r18) {
            fn_8015E8A8(temp_f1_2, M2C_ERROR(/M2C_FIELD(Read, M2C_UNK *, 0) from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            if ((M2C_BITWISE(f32, fn_80030E34(arg7, arg5, (u32) &sp20, (u32) (var_r16 + 0x40), (f32) M2C_FIELD(temp_r22, M2C_UNK *, 0) / lbl_803873E8, (f32) lbl_80387378, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */))) < lbl_80387370) || (fn_8015ECBC((void *) arg7, temp_r29) < M2C_FIELD(&lbl_802A2D0C, f32 *, 8))) {
                M2C_FIELD(arg7, f32 *, 0) = (f32) M2C_FIELD(temp_r29, f32 *, 0);
                M2C_FIELD(arg7, f32 *, 4) = (f32) M2C_FIELD(temp_r29, f32 *, 4);
                M2C_FIELD(arg7, f32 *, 8) = (f32) M2C_FIELD(temp_r29, f32 *, 8);
                return -1U;
            }
            goto block_65;
        }
        return -1U;
    }
block_65:
    return var_r18;
}
