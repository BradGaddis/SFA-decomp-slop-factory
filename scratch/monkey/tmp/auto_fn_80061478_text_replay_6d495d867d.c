#include "types.h"

extern f32 fn_80011C68();                       /* extern */
extern f32 fn_8001475C();                            /* extern */
extern M2C_UNK fn_80014854();                        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s32 lbl_80385D84;
extern s32 lbl_80385D88;
extern s32 lbl_80385D8C;
extern void *lbl_80385D9C;
extern f32 lbl_80385DA0;
extern s16 lbl_80385DA4;
extern const f32 lbl_80387DA4;
extern const f64 lbl_80387DA8;
extern f32 lbl_80387DD4;

u32 fn_80061478(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp1C;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f10_3;
    f32 temp_f10_4;
    f32 temp_f10_5;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f11_3;
    f32 temp_f11_4;
    f32 temp_f11_5;
    f32 temp_f11_6;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f13_3;
    f32 temp_f13_6;
    f32 temp_f13_7;
    f32 temp_f13_8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    f64 temp_f10_6;
    f64 temp_f13_4;
    f64 temp_f13_5;
    f64 var_f1;
    f64 var_f9;
    s16 *var_r4;
    s32 temp_r28;
    s32 temp_r29;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r6;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r26;
    void *temp_r27;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r5;
    void *temp_r6;
    void *temp_r7;
    void *temp_r7_2;
    void *temp_r7_3;
    void *temp_r7_4;

    lbl_80385D84 = -1;
    lbl_80385D88 = -1;
    var_r26 = 0;
    lbl_80385D8C = -1;
    M2C_FIELD(((u8 *)&lbl_802B2CD0 + 0x59A0), s32 *, 0x14) = (s32) M2C_ERROR(/* unknown instruction: mfspr $r0, GQR5 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR5, $r7 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR6, $r0 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR7, $r0 */);
    __typeof__(fn_800147C0(fn_8001475C((u8 *)&lbl_802B2CD0 + 0x59D8), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */))) __m2c_bw1;
    __typeof__(fn_800147C0(fn_80011C68((u8 *)&lbl_802B2CD0 + 0x59D8, arg2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */))) __m2c_bw2;
    if ((s32) arg0 < 0) {
        goto block_62;
    }
    if ((s32) arg0 >= 0x2D0) {
        goto block_62;
    }
    temp_r27 = *((u8 *)&lbl_802B2CD0 + 0x260 + (arg0 * 4));
    if (temp_r27 == NULL) {
        goto block_62;
    }
    temp_r29 = M2C_FIELD(temp_r27, s32 *, 0x4C);
    temp_r28 = M2C_FIELD(temp_r27, s32 *, 0x58);
    sp44 = M2C_FIELD(arg3, f32 *, 0);
    sp48 = M2C_FIELD(arg3, f32 *, 4);
    sp4C = M2C_FIELD(arg3, f32 *, 8);
    sp38 = M2C_FIELD(arg4, f32 *, 0);
    sp3C = M2C_FIELD(arg4, f32 *, 4);
    sp40 = M2C_FIELD(arg4, f32 *, 8);
    if (arg1 == 0) {
        goto block_5;
    }
    __m2c_bw1 = (fn_800147C0(fn_8001475C((u8 *)&lbl_802B2CD0 + 0x59D8), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    lbl_80385DA4 = 1;
    fn_80013454(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    fn_800131C4(&sp38, (void *) arg4, (u8 *)&lbl_802B2CD0 + 0x5A08);
    goto block_8;
block_5:
    if (arg2 == 0) {
        goto block_7;
    }
    __m2c_bw2 = (fn_800147C0(fn_80011C68((u8 *)&lbl_802B2CD0 + 0x59D8, arg2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)));
    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
    lbl_80385DA4 = 1;
    fn_80013454(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    fn_800131C4(&sp38, (void *) arg4, (u8 *)&lbl_802B2CD0 + 0x5A08);
    goto block_8;
block_7:
    fn_80014854((u8 *)&lbl_802B2CD0 + 0x59D8);
    fn_80014854((u8 *)&lbl_802B2CD0 + 0x5A08);
    lbl_80385DA4 = 0;
block_8:
    var_r5 = 1;
    if ((s32) (M2C_FIELD(temp_r27, s16 *, 0x18) + (M2C_FIELD(temp_r27, s16 *, 0x1A) + M2C_FIELD(temp_r27, s16 *, 0x1C))) <= 3) {
        goto block_17;
    }
    temp_f6 = M2C_FIELD(temp_r27, f32 *, 0x24);
    temp_f8 = M2C_FIELD(temp_r27, f32 *, 0x30);
    temp_f9 = M2C_FIELD(temp_r27, f32 *, 0x28);
    temp_f7 = M2C_FIELD(temp_r27, f32 *, 0x34);
    temp_f11 = temp_f8 - temp_f6;
    temp_f8_2 = temp_f7 - temp_f9;
    temp_f28 = M2C_FIELD(temp_r27, f32 *, 0x2C);
    temp_f25 = M2C_FIELD(temp_r27, f32 *, 0x38);
    temp_f10 = temp_f25 - temp_f28;
    temp_f9_2 = temp_f11 * lbl_80387DD4;
    sp2C = temp_f11;
    temp_f24 = temp_f8_2 * lbl_80387DD4;
    sp30 = temp_f8_2;
    temp_f11_2 = temp_f10 * lbl_80387DD4;
    temp_f23 = temp_f9_2 + farg0;
    temp_f13 = temp_f24 + farg0;
    temp_f7_2 = ((temp_f9 + temp_f7) * lbl_80387DD4) - sp48;
    sp34 = temp_f10;
    temp_f12 = temp_f11_2 + farg0;
    sp2C = temp_f9_2;
    sp30 = temp_f24;
    temp_f6_2 = ((temp_f6 + temp_f8) * lbl_80387DD4) - sp44;
    sp34 = temp_f11_2;
    temp_f8_3 = ((temp_f28 + temp_f25) * lbl_80387DD4) - sp4C;
    sp2C = temp_f23;
    temp_f11_3 = (temp_f12 * temp_f12) + ((temp_f23 * temp_f23) + (temp_f13 * temp_f13));
    sp30 = temp_f13;
    temp_f13_2 = (temp_f8_3 * sp40) + ((temp_f6_2 * sp38) + (temp_f7_2 * sp3C));
    sp34 = temp_f12;
    if (lbl_80387DA4 != temp_f11_3) {
        goto block_11;
    }
    var_f9 = lbl_80387DA8;
    goto block_12;
block_11:
    var_f9 = (f64) temp_f11_3 * __frsqrte(temp_f11_3);
block_12:
    temp_f10_2 = (f32) var_f9;
    if (temp_f13_2 < -temp_f10_2) {
        goto block_14;
    }
    if (!(temp_f13_2 > (farg1 + temp_f10_2))) {
        goto block_15;
    }
block_14:
    var_r5 = 0;
    goto block_17;
block_15:
    temp_f12_2 = -((sp38 * temp_f13_2) - temp_f6_2);
    temp_f11_4 = -((sp3C * temp_f13_2) - temp_f7_2);
    temp_f10_3 = -((sp40 * temp_f13_2) - temp_f8_3);
    sp2C = temp_f12_2;
    sp30 = temp_f11_4;
    sp34 = temp_f10_3;
    if (!(((temp_f10_3 * temp_f10_3) + ((temp_f12_2 * temp_f12_2) + (temp_f11_4 * temp_f11_4))) > (temp_f10_2 * temp_f10_2))) {
        goto block_17;
    }
    var_r5 = 0;
block_17:
    if (var_r5 == 0) {
        goto block_62;
    }
    temp_r7 = (u8 *)&lbl_802B2CD0 + 0x59C0;
    temp_r6 = (u8 *)&lbl_802B2CD0 + 0x59CC;
    M2C_FIELD(&lbl_802B2CD0, f32 *, 0x59C0) = sp44;
    M2C_FIELD(temp_r7, f32 *, 4) = sp48;
    M2C_FIELD(temp_r7, f32 *, 8) = sp4C;
    M2C_FIELD(&lbl_802B2CD0, f32 *, 0x59CC) = sp38;
    M2C_FIELD(temp_r6, f32 *, 4) = sp3C;
    M2C_FIELD(temp_r6, f32 *, 8) = sp40;
    lbl_80385D9C = temp_r27;
    lbl_80385DA0 = farg1;
    temp_ret = fn_8005F998(M2C_ERROR(/* Read from unset register $f1 */));
    var_f1 = (*( f64 *)(void *)&(temp_ret));
    if (temp_ret != 0) {
        goto block_62;
    }
    temp_f28_2 = -farg0;
    temp_f29 = lbl_80387DA4;
loop_20:
    var_r6 = M2C_FIELD(temp_r27, s32 *, 0x54);
    temp_r3 = var_r6 + ((sp8 + (M2C_FIELD(temp_r27, s16 *, 0x18) * (sp10 + (spC * M2C_FIELD(temp_r27, s16 *, 0x1C))))) * 4);
    var_r4 = M2C_FIELD(temp_r3, s16 **, 0);
    goto loop_60;
block_21:
    temp_r3_2 = M2C_FIELD(temp_r27, s32 *, 0x50) + (*var_r4 * 0x10);
    if ((s16) M2C_FIELD(temp_r3_2, s16 *, 0) <= 0) {
        goto block_23;
    }
    sp28 = M2C_ERROR(/* psq_l unimplemented */);
    goto block_24;
block_23:
    M2C_ERROR(/* unknown instruction: ps_neg $f0, $f0 */);
    sp28 = -M2C_ERROR(/* psq_l unimplemented */);
block_24:
    temp_f13_3 = (sp28 * sp40) + ((sp20 * sp38) + (sp24 * sp3C));
    if (!(temp_f13_3 < temp_f29)) {
        goto block_59;
    }
    temp_r5 = temp_r29 + (M2C_FIELD(temp_r3_2, s16 *, 0xA) * 0xC);
    temp_f10_4 = M2C_FIELD(temp_r5, f32 *, 0) - sp44;
    temp_f11_5 = M2C_FIELD(temp_r5, f32 *, 4) - sp48;
    temp_f12_3 = M2C_FIELD(temp_r5, f32 *, 8) - sp4C;
    temp_f9_3 = M2C_ERROR(/* psq_l unimplemented */);
    if (!(temp_f9_3 > temp_f29)) {
        goto block_30;
    }
    var_r5_2 = 0;
    temp_f24_2 = (temp_f12_3 * sp40) + ((temp_f10_4 * sp38) + (temp_f11_5 * sp3C));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f24_2 != -temp_f9_3) {
        goto block_31;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f24_2 != (farg1 + temp_f9_3)) {
        goto block_31;
    }
    temp_f25_2 = -((sp38 * temp_f24_2) - temp_f10_4);
    temp_f23_2 = -((sp3C * temp_f24_2) - temp_f11_5);
    temp_f24_3 = -((sp40 * temp_f24_2) - temp_f12_3);
    sp2C = temp_f25_2;
    sp30 = temp_f23_2;
    sp34 = temp_f24_3;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (((temp_f24_3 * temp_f24_3) + ((temp_f25_2 * temp_f25_2) + (temp_f23_2 * temp_f23_2))) != (temp_f9_3 * temp_f9_3)) {
        goto block_31;
    }
    var_r5_2 = 1;
    goto block_31;
block_30:
    var_r5_2 = 1;
block_31:
    if (var_r5_2 == 0) {
        goto block_59;
    }
    temp_f23_3 = ((temp_f12_3 * sp28) + ((temp_f10_4 * sp20) + (temp_f11_5 * sp24))) * __fres(temp_f13_3);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f23_3 != lbl_80387DA4) {
        goto block_59;
    }
    if (!(temp_f23_3 < farg1)) {
        goto block_59;
    }
    var_r6 = (s32) M2C_FIELD(temp_r3_2, s16 *, 2);
    temp_r7_2 = temp_r29 + (M2C_FIELD(temp_r3_2, s16 *, 0xA) * 0xC);
    temp_f9_4 = (sp38 * temp_f23_3) + sp44;
    temp_f10_5 = (sp3C * temp_f23_3) + sp48;
    temp_f11_6 = (sp40 * temp_f23_3) + sp4C;
    sp2C = temp_f9_4 - M2C_FIELD(temp_r7_2, f32 *, 0);
    sp30 = temp_f10_5 - M2C_FIELD(temp_r7_2, f32 *, 4);
    sp34 = temp_f11_6 - M2C_FIELD(temp_r7_2, f32 *, 8);
    if (var_r6 <= 0) {
        goto block_36;
    }
    sp1C = M2C_ERROR(/* psq_l unimplemented */);
    goto block_37;
block_36:
    M2C_ERROR(/* unknown instruction: ps_neg $f0, $f0 */);
    sp1C = -M2C_ERROR(/* psq_l unimplemented */);
block_37:
    M2C_ERROR(/* unknown instruction: ps_mul $f4, $f2, $f3 */);
    var_f1 = ((f64) sp28 * M2C_ERROR(/* unknown instruction: ps_msub $f4, $f0, $f1, $f4 */)) + ((f64) sp24 * (f64) ((M2C_ERROR(/* unknown instruction: ps_merge10 $f2, $f2, $f2 */) * M2C_ERROR(/* psq_l unimplemented */)) - (M2C_ERROR(/* psq_l unimplemented */) * M2C_ERROR(/* unknown instruction: ps_merge10 $f1, $f1, $f1 */))));
    temp_f13_4 = ((f64) sp20 * M2C_ERROR(/* unknown instruction: ps_merge10 $f4, $f4, $f4 */)) + var_f1;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((f32) temp_f13_4 != lbl_80387DA4) {
        goto block_55;
    }
    var_r6 = (s32) M2C_FIELD(temp_r3_2, s16 *, 4);
    temp_r7_3 = temp_r29 + (M2C_FIELD(temp_r3_2, s16 *, 0xC) * 0xC);
    sp2C = temp_f9_4 - M2C_FIELD(temp_r7_3, f32 *, 0);
    sp30 = temp_f10_5 - M2C_FIELD(temp_r7_3, f32 *, 4);
    sp34 = temp_f11_6 - M2C_FIELD(temp_r7_3, f32 *, 8);
    if (var_r6 <= 0) {
        goto block_40;
    }
    sp1C = M2C_ERROR(/* psq_l unimplemented */);
    goto block_41;
block_40:
    M2C_ERROR(/* unknown instruction: ps_neg $f0, $f0 */);
    sp1C = -M2C_ERROR(/* psq_l unimplemented */);
block_41:
    M2C_ERROR(/* unknown instruction: ps_mul $f4, $f2, $f3 */);
    var_f1 = ((f64) sp28 * M2C_ERROR(/* unknown instruction: ps_msub $f4, $f0, $f1, $f4 */)) + ((f64) sp24 * (f64) ((M2C_ERROR(/* unknown instruction: ps_merge10 $f2, $f2, $f2 */) * M2C_ERROR(/* psq_l unimplemented */)) - (M2C_ERROR(/* psq_l unimplemented */) * M2C_ERROR(/* unknown instruction: ps_merge10 $f1, $f1, $f1 */))));
    temp_f13_5 = ((f64) sp20 * M2C_ERROR(/* unknown instruction: ps_merge10 $f4, $f4, $f4 */)) + var_f1;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((f32) temp_f13_5 != lbl_80387DA4) {
        goto block_51;
    }
    var_r6 = (s32) M2C_FIELD(temp_r3_2, s16 *, 6);
    temp_r7_4 = temp_r29 + (M2C_FIELD(temp_r3_2, s16 *, 0xE) * 0xC);
    sp2C = temp_f9_4 - M2C_FIELD(temp_r7_4, f32 *, 0);
    sp30 = temp_f10_5 - M2C_FIELD(temp_r7_4, f32 *, 4);
    sp34 = temp_f11_6 - M2C_FIELD(temp_r7_4, f32 *, 8);
    if (var_r6 <= 0) {
        goto block_44;
    }
    sp1C = M2C_ERROR(/* psq_l unimplemented */);
    goto block_45;
block_44:
    M2C_ERROR(/* unknown instruction: ps_neg $f0, $f0 */);
    sp1C = -M2C_ERROR(/* psq_l unimplemented */);
block_45:
    M2C_ERROR(/* unknown instruction: ps_mul $f4, $f2, $f3 */);
    var_f1 = ((f64) sp28 * M2C_ERROR(/* unknown instruction: ps_msub $f4, $f0, $f1, $f4 */)) + ((f64) sp24 * (f64) ((M2C_ERROR(/* unknown instruction: ps_merge10 $f2, $f2, $f2 */) * M2C_ERROR(/* psq_l unimplemented */)) - (M2C_ERROR(/* psq_l unimplemented */) * M2C_ERROR(/* unknown instruction: ps_merge10 $f1, $f1, $f1 */))));
    temp_f10_6 = ((f64) sp20 * M2C_ERROR(/* unknown instruction: ps_merge10 $f4, $f4, $f4 */)) + var_f1;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((f32) temp_f10_6 != lbl_80387DA4) {
        goto block_47;
    }
    var_r26 = 1;
    lbl_80385D88 = (s32) *var_r4;
    goto block_62;
block_47:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((f32) temp_f10_6 != temp_f28_2) {
        goto block_59;
    }
    temp_r3_3 = temp_r29 + (M2C_FIELD(temp_r3_2, s16 *, 0xA) * 0xC);
    temp_f13_6 = (sp1C * sp34) + ((sp14 * sp2C) + (sp18 * sp30));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f13_6 != temp_f28_2) {
        goto block_59;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f13_6 != ((sp1C * (M2C_FIELD(temp_r3_3, f32 *, 8) - M2C_FIELD(temp_r7_4, f32 *, 8))) + ((sp14 * (M2C_FIELD(temp_r3_3, f32 *, 0) - M2C_FIELD(temp_r7_4, f32 *, 0))) + (sp18 * (M2C_FIELD(temp_r3_3, f32 *, 4) - M2C_FIELD(temp_r7_4, f32 *, 4)))) + farg0)) {
        goto block_59;
    }
    var_r26 = 1;
    lbl_80385D88 = (s32) *var_r4;
    goto block_62;
block_51:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((f32) temp_f13_5 != temp_f28_2) {
        goto block_59;
    }
    temp_r3_4 = temp_r29 + (M2C_FIELD(temp_r3_2, s16 *, 0xE) * 0xC);
    temp_f13_7 = (sp1C * sp34) + ((sp14 * sp2C) + (sp18 * sp30));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f13_7 != temp_f28_2) {
        goto block_59;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f13_7 != ((sp1C * (M2C_FIELD(temp_r3_4, f32 *, 8) - M2C_FIELD(temp_r7_3, f32 *, 8))) + ((sp14 * (M2C_FIELD(temp_r3_4, f32 *, 0) - M2C_FIELD(temp_r7_3, f32 *, 0))) + (sp18 * (M2C_FIELD(temp_r3_4, f32 *, 4) - M2C_FIELD(temp_r7_3, f32 *, 4)))) + farg0)) {
        goto block_59;
    }
    var_r26 = 1;
    lbl_80385D88 = (s32) *var_r4;
    goto block_62;
block_55:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((f32) temp_f13_4 != temp_f28_2) {
        goto block_59;
    }
    temp_r3_5 = temp_r29 + (M2C_FIELD(temp_r3_2, s16 *, 0xC) * 0xC);
    temp_f13_8 = (sp1C * sp34) + ((sp14 * sp2C) + (sp18 * sp30));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f13_8 != temp_f28_2) {
        goto block_59;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f13_8 != ((sp1C * (M2C_FIELD(temp_r3_5, f32 *, 8) - M2C_FIELD(temp_r7_2, f32 *, 8))) + ((sp14 * (M2C_FIELD(temp_r3_5, f32 *, 0) - M2C_FIELD(temp_r7_2, f32 *, 0))) + (sp18 * (M2C_FIELD(temp_r3_5, f32 *, 4) - M2C_FIELD(temp_r7_2, f32 *, 4)))) + farg0)) {
        goto block_59;
    }
    var_r26 = 1;
    lbl_80385D88 = (s32) *var_r4;
    goto block_62;
block_59:
    var_r4 += 2;
loop_60:
    if (var_r4 != (u32) M2C_FIELD(temp_r3, u32 *, 4)) {
        goto block_21;
    }
    temp_ret_2 = fn_8005F634((u32) &sp10, (u32) &spC, (u32) &sp8, (u32) var_r6, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), (f32) var_f1, M2C_ERROR(/* Read from unset register $f2 */));
    var_f1 = (*( f64 *)(void *)&(temp_ret_2));
    if (temp_ret_2 == 0) {
        goto loop_20;
    }
block_62:
    if (arg5 == 0) {
        goto block_64;
    }
    M2C_FIELD(arg5, s16 *, 0) = -1;
    M2C_FIELD(arg5, s16 *, 4) = (s16) lbl_80385D88;
    M2C_FIELD(arg5, s16 *, 2) = -1;
block_64:
    M2C_ERROR(/* unknown instruction: mtspr GQR5, $r0 */);
    return var_r26;
}