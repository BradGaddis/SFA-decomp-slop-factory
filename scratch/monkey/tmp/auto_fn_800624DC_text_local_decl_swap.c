#include "types.h"

f32 fn_80011C68(void *, u32);                       /* extern */
f32 fn_8001475C(void *, u32);                       /* extern */
f32 fn_80014854(void *);                            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s32 lbl_80385D84;
extern s32 lbl_80385D88;
extern s32 lbl_80385D8C;
extern s16 lbl_80385D98;
extern void *lbl_80385D9C;
extern f32 lbl_80385DA0;
extern s16 lbl_80385DA4;
extern u8 lbl_80385DC4;
extern const f32 lbl_80387DA0;
extern const f32 lbl_80387DA4;
extern f32 lbl_80387DB4;

u32 fn_800624DC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp28;
    f32 sp1C;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f10;
    u32 temp_ret;
    f32 temp_f10_3;
    f32 temp_f10_4;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f13_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_5;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    f32 temp_f9_5;
    f32 temp_f9_6;
    f32 temp_f9_7;
    f32 temp_ret_5;
    f32 var_f1;
    f32 var_f31;
    f32 var_f6;
    f32 var_f7;
    f64 temp_f21_3;
    f64 temp_f21_4;
    f64 temp_f8_4;
    f64 var_f1_2;
    s16 *var_r4;
    s16 temp_r3_6;
    s16 var_r0;
    s16 var_r26;
    s32 temp_r28;
    s32 temp_r29;
    s32 temp_r4_2;
    s32 var_r19;
    s32 var_r5;
    f32 temp_f10_2;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_6;
    u32 temp_ret_7;
    void *temp_r27;
    void *temp_r30;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r4;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r6;
    void *temp_r7;
    u8 *var_r3;
    u8 *var_r6;

    u32 sp2C;
    u32 sp30;
    u32 sp20;
    u32 sp24;
    u32 sp14;
    var_f1 = farg0;
    temp_f29 = var_f1;
    lbl_80385D84 = -1;
    var_f31 = farg1;
    lbl_80385D88 = -1;
    lbl_80385D8C = -1;
    var_r26 = -1;
    temp_r30 = (u8 *)&lbl_802B2CD0 + 0x59A0;
    M2C_FIELD(temp_r30, s32 *, 0x14) = (s32) M2C_ERROR(/* unknown instruction: mfspr $r0, GQR5 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR5, $r3 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR6, $r0 */);
    var_r3 = (void *)0x06060000;
    M2C_ERROR(/* unknown instruction: mtspr GQR7, $r0 */);
    if (((s32) arg0 >= 0) && ((s32) arg0 < 0x2D0)) {
        var_r3 = (u8 *)&lbl_802B2CD0 + 0x260;
        temp_r27 = (void *)(*(var_r3 + (arg0 * 4)));
        if (temp_r27 != NULL) {
            temp_f11 = M2C_FIELD(arg3, f32 *, 0);
            temp_f10 = M2C_FIELD(arg3, f32 *, 4);
            var_r19 = 1;
            temp_f9 = M2C_FIELD(arg3, f32 *, 8);
            sp50 = temp_f11;
            sp54 = temp_f10;
            sp58 = temp_f9;
            sp44 = M2C_FIELD(arg4, f32 *, 0);
            sp48 = M2C_FIELD(arg4, f32 *, 4);
            sp4C = M2C_FIELD(arg4, f32 *, 8);
            temp_f6 = farg1 + (M2C_FIELD(temp_r27, f32 *, 0x48) + temp_f29);
            temp_f24 = temp_f6 * temp_f6;
            if (arg1 != 0) {
                temp_ret = fn_80013454(var_f1, farg1, farg2, farg3, farg4, temp_f6);
                var_f1 = M2C_BITWISE(f32, temp_ret);
                var_r3 = (unsigned char *)(temp_ret);
                temp_f10_2 = M2C_FIELD(arg3, f32 *, 4) - sp3C;
                temp_f9_2 = M2C_FIELD(arg3, f32 *, 0) - sp38;
                temp_f7 = M2C_FIELD(arg3, f32 *, 8) - sp40;
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (((temp_f7 * temp_f7) + ((temp_f9_2 * temp_f9_2) + (temp_f10_2 * temp_f10_2))) == temp_f24) {
                    temp_f1 = M2C_BITWISE(f32, fn_800147C0(fn_8001475C((u8 *)&lbl_802B2CD0 + 0x59D8, arg1), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)));
                    lbl_80385DA4 = 1;
                    temp_ret_2 = fn_800131C4(M2C_BITWISE(f32, fn_80013454(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */))), M2C_ERROR(/* Read from unset register $f2 */));
                    var_f1 = M2C_BITWISE(f32, temp_ret_2);
                    var_r3 = (unsigned char *)(temp_ret_2);
                } else {
                    var_r19 = 0;
                }
            } else if (arg2 != 0) {
                temp_ret_3 = fn_80015884(var_f1, farg1);
                var_f1 = M2C_BITWISE(f32, temp_ret_3);
                var_r3 = (unsigned char *)(temp_ret_3);
                temp_f10_3 = M2C_FIELD(arg3, f32 *, 4) - sp3C;
                temp_f9_3 = M2C_FIELD(arg3, f32 *, 0) - sp38;
                temp_f7_2 = M2C_FIELD(arg3, f32 *, 8) - sp40;
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (((temp_f7_2 * temp_f7_2) + ((temp_f9_3 * temp_f9_3) + (temp_f10_3 * temp_f10_3))) == temp_f24) {
                    temp_f1_2 = M2C_BITWISE(f32, fn_800147C0(fn_80011C68((u8 *)&lbl_802B2CD0 + 0x59D8, arg2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)));
                    lbl_80385DA4 = 1;
                    temp_ret_4 = fn_800131C4(M2C_BITWISE(f32, fn_80013454(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */))), M2C_ERROR(/* Read from unset register $f2 */));
                    var_f1 = M2C_BITWISE(f32, temp_ret_4);
                    var_r3 = (unsigned char *)(temp_ret_4);
                } else {
                    var_r19 = 0;
                }
            } else {
                temp_f8 = temp_f10 - M2C_FIELD(temp_r27, f32 *, 0x40);
                temp_f7_3 = temp_f11 - M2C_FIELD(temp_r27, f32 *, 0x3C);
                temp_f9_4 = temp_f9 - M2C_FIELD(temp_r27, f32 *, 0x44);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (((temp_f9_4 * temp_f9_4) + ((temp_f7_3 * temp_f7_3) + (temp_f8 * temp_f8))) == temp_f24) {
                    fn_80014854((u8 *)&lbl_802B2CD0 + 0x59D8);
                    temp_ret_5 = fn_80014854((u8 *)&lbl_802B2CD0 + 0x5A08);
                    var_f1 = temp_ret_5;
                    var_r3 = M2C_BITWISE(void *, temp_ret_5);
                    lbl_80385DA4 = 0;
                } else {
                    var_r19 = 0;
                }
            }
            temp_r29 = M2C_FIELD(temp_r27, s32 *, 0x4C);
            temp_r28 = M2C_FIELD(temp_r27, s32 *, 0x58);
            if (var_r19 != 0) {
                temp_f21 = M2C_FIELD(temp_r27, f32 *, 0x40) - sp54;
                temp_f12 = M2C_FIELD(temp_r27, f32 *, 0x48) + temp_f29;
                temp_f13 = M2C_FIELD(temp_r27, f32 *, 0x3C) - sp50;
                temp_f9_5 = M2C_FIELD(temp_r27, f32 *, 0x44) - sp58;
                temp_f22 = (temp_f9_5 * sp4C) + ((temp_f13 * sp44) + (temp_f21 * sp48));
                if ((temp_f22 < -temp_f12) || (temp_f22 > (farg1 + temp_f12))) {
                    var_r19 = 0;
                } else {
                    temp_f7_4 = -((sp44 * temp_f22) - temp_f13);
                    temp_f6_2 = -((sp48 * temp_f22) - temp_f21);
                    temp_f10_4 = -((sp4C * temp_f22) - temp_f9_5);
                    sp38 = temp_f7_4;
                    sp3C = temp_f6_2;
                    sp40 = temp_f10_4;
                    if (((temp_f10_4 * temp_f10_4) + ((temp_f7_4 * temp_f7_4) + (temp_f6_2 * temp_f6_2))) > (temp_f12 * temp_f12)) {
                        var_r19 = 0;
                    }
                }
            }
            if (var_r19 != 0) {
                temp_r7 = (u8 *)&lbl_802B2CD0 + 0x59C0;
                temp_r6 = (u8 *)&lbl_802B2CD0 + 0x59CC;
                M2C_FIELD(&lbl_802B2CD0, f32 *, 0x59C0) = sp50;
                M2C_FIELD(temp_r7, f32 *, 4) = sp54;
                M2C_FIELD(temp_r7, f32 *, 8) = sp58;
                M2C_FIELD(&lbl_802B2CD0, f32 *, 0x59CC) = sp44;
                M2C_FIELD(temp_r6, f32 *, 4) = sp48;
                M2C_FIELD(temp_r6, f32 *, 8) = sp4C;
                lbl_80385D9C = temp_r27;
                lbl_80385DA0 = farg1;
                temp_ret_6 = fn_8005F998(var_f1);
                var_f1_2 = (unsigned char *) ((unsigned char *) (M2C_BITWISE(f64, temp_ret_6)));
                var_r3 = (unsigned char *) (temp_ret_6);
                if (var_r3 == NULL) {
                    temp_f28 = lbl_80387DA4;
                    do {
                        var_r6 = M2C_FIELD(temp_r27, void **, 0x54);
                        temp_r3 = var_r6 + ((sp8 + (M2C_FIELD(temp_r27, s16 *, 0x18) * (sp10 + (spC * M2C_FIELD(temp_r27, s16 *, 0x1C))))) * 4);
                        var_r4 = (s16 *) M2C_FIELD(temp_r3, s16 **, 0);
loop_68:
                        if (var_r4 != (u32) (s16 *) M2C_FIELD(temp_r3, u32 *, 4)) {
                            temp_r3_2 = (void *) (M2C_FIELD(temp_r27, s32 *, 0x50) + (*var_r4 * 0x10));
                            if ((s16) M2C_FIELD(temp_r3_2, s16 *, 0) > 0) {
                                sp34 = M2C_ERROR(/* psq_l unimplemented */);
                            } else {
                                M2C_ERROR(/* unknown instruction: ps_neg $f0, $f0 */);
                                sp34 = -M2C_ERROR(/* psq_l unimplemented */);
                            }
                            temp_f24_2 = (sp34 * sp4C) + ((sp2C * sp44) + (sp30 * sp48));
                            if ((temp_f24_2 < temp_f28) || (((s8) lbl_80385DC4 != 0) && (temp_f24_2 > temp_f28))) {
                                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                if (temp_f24_2 == lbl_80387DA4) {
                                    var_f7 = lbl_80387DA4;
                                } else {
                                    var_f7 = (void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) (temp_f29)))))))))))));
                                }
                                temp_r5 = (void *) (temp_r29 + (M2C_FIELD(temp_r3_2, s16 *, 0xA) * 0xC));
                                temp_f8_2 = M2C_FIELD(temp_r5, f32 *, 0) - sp50;
                                temp_f9_6 = M2C_FIELD(temp_r5, f32 *, 4) - sp54;
                                temp_f13_2 = M2C_FIELD(temp_r5, f32 *, 8) - sp58;
                                temp_f6_3 = M2C_ERROR(/* psq_l unimplemented */);
                                if (temp_f6_3 > lbl_80387DA4) {
                                    var_r5 = 0;
                                    temp_f22_2 = (temp_f13_2 * sp4C) + ((temp_f8_2 * sp44) + (temp_f9_6 * sp48));
                                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                    if (temp_f22_2 == -temp_f6_3) {
                                        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                                        if (temp_f22_2 == (var_f31 + temp_f6_3)) {
                                            temp_f21_2 = -((sp44 * temp_f22_2) - temp_f8_2);
                                            temp_f26 = -((sp48 * temp_f22_2) - temp_f9_6);
                                            temp_f25 = -((sp4C * temp_f22_2) - temp_f13_2);
                                            sp38 = temp_f21_2;
                                            sp3C = temp_f26;
                                            sp40 = temp_f25;
                                            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                                            if (((temp_f25 * temp_f25) + ((temp_f21_2 * temp_f21_2) + (temp_f26 * temp_f26))) == (temp_f6_3 * temp_f6_3)) {
                                                var_r5 = 1;
                                            }
                                        }
                                    }
                                } else {
                                    var_r5 = 1;
                                }
                                if (var_r5 != 0) {
                                    temp_f6_4 = ((temp_f13_2 * sp34) + ((temp_f8_2 * sp2C) + (temp_f9_6 * sp30))) * __fres(temp_f24_2);
                                    (unsigned char *) (unsigned char *) M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                    if (((unsigned char *) (unsigned char *) (unsigned char *) (unsigned char *) (unsigned char *) (unsigned char *) (unsigned char *) (unsigned char *) (unsigned char *) (unsigned char *) (unsigned char *) (unsigned char *) temp_f6_4 == (unsigned char *) lbl_80387DA4) && (temp_f6_4 < var_f31)) {
                                        temp_f8_3 = (sp44 * temp_f6_4) + sp50;
                                        var_r6 = (unsigned char *) (temp_r29 + (M2C_FIELD(temp_r3_2, s16 *, 0xA) * 0xC));
                                        temp_f9_7 = (sp48 * temp_f6_4) + sp54;
                                        temp_f25_2 = (sp4C * temp_f6_4) + sp58;
                                        sp38 = temp_f8_3 - M2C_FIELD(var_r6, f32 *, 0);
                                        sp3C = temp_f9_7 - M2C_FIELD(var_r6, f32 *, 4);
                                        sp40 = temp_f25_2 - M2C_FIELD(var_r6, f32 *, 8);
                                        if ((s16) M2C_FIELD(temp_r3_2, s16 *, 2) > 0) {
                                            sp28 = M2C_ERROR(/* psq_l unimplemented */);
                                        } else {
                                            M2C_ERROR(/* unknown instruction: ps_neg $f0, $f0 */);
                                            sp28 = -M2C_ERROR(/* psq_l unimplemented */);
                                        }
                                        temp_f13_3 = -var_f7;
                                        M2C_ERROR(/* unknown instruction: ps_mul $f4, $f2, $f3 */);
                                        var_f1_2 = ((f64) sp34 * M2C_ERROR(/* unknown instruction: ps_msub $f4, $f0, $f1, $f4 */)) + ((f64) sp30 * (f64) ((M2C_ERROR(/* unknown instruction: ps_merge10 $f2, $f2, $f2 */) * M2C_ERROR(/* psq_l unimplemented */)) - (M2C_ERROR(/* psq_l unimplemented */) * M2C_ERROR(/* unknown instruction: ps_merge10 $f1, $f1, $f1 */))));
                                        temp_f21_3 = ((f64) sp2C * M2C_ERROR(/* unknown instruction: ps_merge10 $f4, $f4, $f4 */)) + var_f1_2;
                                        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                        if ((f32) temp_f21_3 == temp_f13_3) {
                                            var_r6 = (unsigned char *) (temp_r29 + (M2C_FIELD(temp_r3_2, s16 *, 0xC) * 0xC));
                                            sp38 = temp_f8_3 - M2C_FIELD(var_r6, f32 *, 0);
                                            sp3C = temp_f9_7 - M2C_FIELD(var_r6, f32 *, 4);
                                            sp40 = temp_f25_2 - M2C_FIELD(var_r6, f32 *, 8);
                                            if ((s16) M2C_FIELD(temp_r3_2, s16 *, 4) > 0) {
                                                sp28 = M2C_ERROR(/* psq_l unimplemented */);
                                            } else {
                                                M2C_ERROR(/* unknown instruction: ps_neg $f0, $f0 */);
                                                sp28 = -M2C_ERROR(/* psq_l unimplemented */);
                                            }
                                            M2C_ERROR(/* unknown instruction: ps_mul $f4, $f2, $f3 */);
                                            var_f1_2 = ((f64) sp34 * M2C_ERROR(/* unknown instruction: ps_msub $f4, $f0, $f1, $f4 */)) + ((f64) sp30 * (f64) ((M2C_ERROR(/* unknown instruction: ps_merge10 $f2, $f2, $f2 */) * M2C_ERROR(/* psq_l unimplemented */)) - (M2C_ERROR(/* psq_l unimplemented */) * M2C_ERROR(/* unknown instruction: ps_merge10 $f1, $f1, $f1 */))));
                                            temp_f21_4 = ((f64) sp2C * M2C_ERROR(/* unknown instruction: ps_merge10 $f4, $f4, $f4 */)) + var_f1_2;
                                            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                            if ((f32) temp_f21_4 == temp_f13_3) {
                                                var_r6 = (unsigned char *) (temp_r29 + (M2C_FIELD(temp_r3_2, s16 *, 0xE) * 0xC));
                                                sp38 = temp_f8_3 - M2C_FIELD(var_r6, f32 *, 0);
                                                sp3C = temp_f9_7 - M2C_FIELD(var_r6, f32 *, 4);
                                                sp40 = temp_f25_2 - M2C_FIELD(var_r6, f32 *, 8);
                                                if ((s16) M2C_FIELD(temp_r3_2, s16 *, 6) > 0) {
                                                    sp28 = M2C_ERROR(/* psq_l unimplemented */);
                                                } else {
                                                    M2C_ERROR(/* unknown instruction: ps_neg $f0, $f0 */);
                                                    sp28 = -M2C_ERROR(/* psq_l unimplemented */);
                                                }
                                                M2C_ERROR(/* unknown instruction: ps_mul $f4, $f2, $f3 */);
                                                var_f1_2 = ((f64) sp34 * M2C_ERROR(/* unknown instruction: ps_msub $f4, $f0, $f1, $f4 */)) + ((f64) sp30 * (f64) ((M2C_ERROR(/* unknown instruction: ps_merge10 $f2, $f2, $f2 */) * M2C_ERROR(/* psq_l unimplemented */)) - (M2C_ERROR(/* psq_l unimplemented */) * M2C_ERROR(/* unknown instruction: ps_merge10 $f1, $f1, $f1 */))));
                                                temp_f8_4 = ((f64) sp2C * M2C_ERROR(/* unknown instruction: ps_merge10 $f4, $f4, $f4 */)) + var_f1_2;
                                                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                                if ((f32) temp_f8_4 == temp_f13_3) {
                                                    var_f31 = temp_f6_4;
                                                    var_r26 = *var_r4;
                                                } else {
                                                    (void *) M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                                    if ((f32) (void *) (void *) (void *) (void *) (void *) (void *) (void *) (void *) (void *) (void *) (void *) (void *) temp_f8_4 == temp_f13_3) {
                                                        temp_r3_3 = (void *) (temp_r29 + (M2C_FIELD(temp_r3_2, s16 *, 0xA) * 0xC));
                                                        temp_f24_3 = (sp28 * sp40) + ((sp20 * sp38) + (sp24 * sp3C));
                                                        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                                        if (temp_f24_3 == temp_f13_3) {
                                                            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                                                            if (temp_f24_3 == ((sp28 * (M2C_FIELD(temp_r3_3, f32 *, 8) - M2C_FIELD(var_r6, f32 *, 8))) + ((sp20 * (M2C_FIELD(temp_r3_3, f32 *, 0) - M2C_FIELD(var_r6, f32 *, 0))) + (sp24 * (M2C_FIELD(temp_r3_3, f32 *, 4) - M2C_FIELD(var_r6, f32 *, 4)))) + var_f7)) {
                                                                var_f31 = temp_f6_4;
                                                                var_r26 = *var_r4;
                                                            }
                                                        }
                                                    }
                                                }
                                            } else {
                                                M2C_ERROR(/* (void *) unknown instruction: cror eq, gt, eq */);
                                                if ((f32) (void *) (void *) (void *) (void *) (void *) (void *) (void *) (void *) (void *) (void *) (void *) (void *) temp_f21_4 == temp_f13_3) {
                                                    temp_r3_4 = (void *) (temp_r29 + (M2C_FIELD(temp_r3_2, s16 *, 0xE) * 0xC));
                                                    temp_f27 = (sp28 * sp40) + ((sp20 * sp38) + (sp24 * sp3C));
                                                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                                    if (temp_f27 == temp_f13_3) {
                                                        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                                                        if (temp_f27 == ((sp28 * (M2C_FIELD(temp_r3_4, f32 *, 8) - M2C_FIELD(var_r6, f32 *, 8))) + ((sp20 * (M2C_FIELD(temp_r3_4, f32 *, 0) - M2C_FIELD(var_r6, f32 *, 0))) + (sp24 * (M2C_FIELD(temp_r3_4, f32 *, 4) - M2C_FIELD(var_r6, f32 *, 4)))) + var_f7)) {
                                                            var_f31 = temp_f6_4;
                                                            var_r26 = *var_r4;
                                                        }
                                                    }
                                                }
                                            }
                                        } else {
                                            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                            if ((f32) temp_f21_3 == temp_f13_3) {
                                                temp_r3_5 = (void *) (temp_r29 + (M2C_FIELD(temp_r3_2, s16 *, 0xC) * 0xC));
                                                temp_f21_5 = (sp28 * sp40) + ((sp20 * sp38) + (sp24 * sp3C));
                                                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                                if (temp_f21_5 == temp_f13_3) {
                                                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                                                    if (temp_f21_5 == ((sp28 * (M2C_FIELD(temp_r3_5, f32 *, 8) - M2C_FIELD(var_r6, f32 *, 8))) + ((sp20 * (M2C_FIELD(temp_r3_5, f32 *, 0) - M2C_FIELD(var_r6, f32 *, 0))) + (sp24 * (M2C_FIELD(temp_r3_5, f32 *, 4) - M2C_FIELD(var_r6, f32 *, 4)))) + var_f7)) {
                                                        var_f31 = temp_f6_4;
                                                        var_r26 = *var_r4;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            var_r4 += 2;
                            goto loop_68;
                        }
                        temp_ret_7 = fn_8005F634((u32) &sp10, (u32) &spC, (u32) &sp8, (u32) var_r6, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), (f32) var_f1_2, M2C_ERROR(/* Read from unset register $f2 */));
                        var_f1_2 = M2C_BITWISE(f64, temp_ret_7);
                        var_r3 = (unsigned char *) (temp_ret_7);
                    } while (var_r3 == NULL);
                }
            }
        }
    }
    lbl_80385D88 = (s32) var_r26;
    if (var_f31 == farg1) {
        var_f6 = lbl_80387DB4;
    } else {
        var_f6 = farg1 - var_f31;
    }
    M2C_ERROR(/* unknown instruction: mtspr GQR5, $r0 */);
    if (arg5 != 0) {
        M2C_FIELD(arg5, s16 *, 0) = -1;
        M2C_FIELD(arg5, s16 *, 4) = var_r26;
        M2C_FIELD(arg5, s16 *, 2) = -1;
        if (((s32) arg0 < 0) || ((s32) arg0 >= 0x2D0)) {
            var_r0 = lbl_80385D98;
        } else {
            var_r3 = (u8 *)&lbl_802B2CD0 + 0x260;
            temp_r4 = (void *) (*(var_r3 + (arg0 * 4)));
            if (temp_r4 == NULL) {
                var_r0 = lbl_80385D98;
            } else if ((var_r26 < 0) || (var_r26 >= (s16) M2C_FIELD(temp_r4, s16 *, 0x20))) {
                var_r0 = lbl_80385D98;
            } else {
                var_r3 = (void *) (var_r26 * 0x10);
                var_r0 = (s16) (s8) *(M2C_FIELD(temp_r4, s32 *, 0x50) + (var_r3 + 8));
            }
        }
        M2C_FIELD(arg5, s16 *, 6) = var_r0;
        if (((s32) arg0 >= 0) && ((s32) arg0 < 0x2D0) && (var_r3 = (u8 *)&(void *) lbl_802B2CD0 + 0x260, temp_r5_2 = *(var_r3 + (arg0 * 4)), ((temp_r5_2 == NULL) == 0)) && (var_r26 >= 0) && (var_r26 < (s16) M2C_FIELD(temp_r5_2, s16 *, 0x20))) {
            M2C_FIELD(temp_r30, s32 *, 0x14) = (s32) M2C_ERROR(/* unknown instruction: mfspr $r6, GQR5 */);
            M2C_ERROR(/* unknown instruction: mtspr GQR5, $r3 */);
            M2C_ERROR(/* unknown instruction: mtspr GQR6, $r3 */);
            M2C_ERROR(/M2C_FIELD(unknown, M2C_UNK *, 0) instruction: mtspr GQR7, $r3 */);
            temp_r3_6 = *(M2C_FIELD(temp_r5_2, s32 *, 0x50) + (var_r26 * 0x10));
            temp_r4_2 = M2C_FIELD(temp_r5_2, s32 *, 0x58);
            if (temp_r3_6 > 0) {
                var_r3 = (unsigned char *) (temp_r4_2 + ((temp_r3_6 - 1) * 6));
                sp1C = M2C_ERROR(/* psq_l unimplemented */);
            } else {
                var_r3 = (unsigned char *) (temp_r4_2 - ((temp_r3_6 + 1) * 6));
                M2C_ERROR(/* unknown instruction: ps_neg $f0, $f0 */);
                sp1C = -M2C_ERROR(/* psq_l unimplemented */);
            }
            M2C_ERROR(/* unknown instruction: mtspr GQR5, $r0 */);
            if (arg1 != 0) {
                M2C_FIELD(arg5, f32 *, 8) = (f32) ((sp1C * M2C_FIELD(arg1, f32 *, 0x18)) + ((sp14 * M2C_FIELD(arg1, f32 *, 0)) + (sp18 * M2C_FIELD(arg1, f32 *, 0xC))));
                M2C_FIELD(arg5, f32 *, 0xC) = (f32) ((sp1C * M2C_FIELD(arg1, f32 *, 0x1C)) + ((sp14 * M2C_FIELD(arg1, f32 *, 4)) + (sp18 * M2C_FIELD(arg1, f32 *, 0x10))));
                M2C_FIELD(arg5, f32 *, 0x10) = (f32) ((sp1C * M2C_FIELD(arg1, f32 *, 0x20)) + ((sp14 * M2C_FIELD(arg1, f32 *, 8)) + (sp18 * M2C_FIELD(arg1, f32 *, 0x14))));
            } else if (arg2 != 0) {
                M2C_FIELD(arg5, f32 *, 8) = (f32) ((sp1C * M2C_FIELD(arg2, f32 *, 0x20)) + ((sp14 * M2C_FIELD(arg2, f32 *, 0)) + (sp18 * M2C_FIELD(arg2, f32 *, 0x10))));
                M2C_FIELD(arg5, f32 *, 0xC) = (f32) ((sp1C * M2C_FIELD(arg2, f32 *, 0x24)) + ((sp14 * M2C_FIELD(arg2, f32 *, 4)) + (sp18 * M2C_FIELD(arg2, f32 *, 0x14))));
                M2C_FIELD(arg5, f32 *, 0x10) = (f32) ((sp1C * M2C_FIELD(arg2, f32 *, 0x28)) + ((sp14 * M2C_FIELD(arg2, f32 *, 8)) + (sp18 * M2C_FIELD(arg2, f32 *, 0x18))));
            } else {
                M2C_FIELD(arg5, f32 *, 8) = sp14;
                M2C_FIELD(arg5, f32 *, 0xC) = sp18;
                M2C_FIELD(arg5, f32 *, 0x10) = sp1C;
            }
        } else {
            M2C_FIELD(arg5, f32 *, 8) = (f32) lbl_80387DA4;
            M2C_FIELD(arg5, f32 *, 0xC) = (f32) lbl_80387DA0;
            M2C_FIELD(arg5, f32 *, 0x10) = (f32) lbl_80387DA4;
        }
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (var_f6 == lbl_80387DA4) {
            M2C_FIELD(arg5, f32 *, 0x14) = (f32) ((var_f31 * M2C_FIELD(arg4, f32 *, 0)) + M2C_FIELD(arg3, f32 *, 0));
            M2C_FIELD(arg5, f32 *, 0x18) = (f32) ((var_f31 * M2C_FIELD(arg4, f32 *, 4)) + M2C_FIELD(arg3, f32 *, 4));
            M2C_FIELD(arg5, f32 *, 0x1C) = (f32) ((var_f31 * M2C_FIELD(arg4, f32 *, 8)) + M2C_FIELD(arg3, f32 *, 8));
        }
        M2C_FIELD(arg5, f32 *, 0x2C) = var_f6;
        M2C_FIELD(arg5, f32 *, 0x20) = (f32) lbl_80387DA4;
        M2C_FIELD(arg5, f32 *, 0x24) = (f32) lbl_80387DA4;
        M2C_FIELD(arg5, f32 *, 0x28) = (f32) lbl_80387DA4;
        M2C_FIELD(arg5, s32 *, 0x30) = 0;
    }
    return (u32) var_r3;
}
