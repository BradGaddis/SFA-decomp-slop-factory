#include "types.h"

extern M2C_UNK fn_7_8FE0();                          /* extern */
extern u32 fn_8001B7E4();                                  /* extern */
extern s32 fn_8_40D0();                        /* extern */
extern M2C_UNK fn_8_4144(); /* extern */
extern M2C_UNK fn_8_4174();           /* extern */
extern M2C_UNK fn_8_4DDC();                             /* extern */
extern M2C_UNK fn_8_4E04();                     /* extern */
extern s32 fn_8_7CC0();                                    /* extern */
extern void fn_7_7D94();
extern u8 *lbl_7_bss_10;
__declspec(section ".data") extern s32 lbl_7_bss_18;
__declspec(section ".data") extern M2C_UNK lbl_7_data_77C;
__declspec(section ".data") extern M2C_UNK lbl_7_data_954;
__declspec(section ".data") extern f32 lbl_7_rodata_1B4;
__declspec(section ".data") extern f32 lbl_7_rodata_1BC;
__declspec(section ".data") extern f32 lbl_7_rodata_228;
__declspec(section ".data") extern f32 lbl_7_rodata_270;
__declspec(section ".data") extern f32 lbl_7_rodata_288;
__declspec(section ".data") extern f32 lbl_7_rodata_28C;
__declspec(section ".data") extern f32 lbl_7_rodata_290;
__declspec(section ".data") extern M2C_UNK lbl_7_rodata_294;
__declspec(section ".data") extern f32 lbl_7_rodata_2A4;
__declspec(section ".data") extern f32 lbl_7_rodata_2A8;
__declspec(section ".data") extern f32 lbl_7_rodata_2AC;
__declspec(section ".data") extern f32 lbl_7_rodata_2B0;
__declspec(section ".data") extern f32 lbl_7_rodata_2B4;
__declspec(section ".data") extern f32 lbl_7_rodata_2B8;
__declspec(section ".data") extern f32 lbl_7_rodata_2BC;
__declspec(section ".data") extern f32 lbl_7_rodata_2C0;
__declspec(section ".data") extern f32 lbl_7_rodata_2C4;
__declspec(section ".data") extern f64 lbl_7_rodata_2C8;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_8029A8B0;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2D0C;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern f32 lbl_80385AF8;
extern f32 lbl_80385B00;
extern s8 lbl_80386148;

void fn_7_6264(u8 *arg0) {
    M2C_UNK sp288;
    M2C_UNK sp264;
    M2C_UNK sp240;
    M2C_UNK sp21C;
    M2C_UNK sp1F8;
    M2C_UNK sp1D4;
    M2C_UNK sp1B0;
    M2C_UNK sp18C;
    M2C_UNK sp168;
    M2C_UNK sp144;
    M2C_UNK sp120;
    M2C_UNK spFC;
    M2C_UNK spD8;
    M2C_UNK spB4;
    M2C_UNK sp90;
    M2C_UNK sp6C;
    M2C_UNK sp48;
    M2C_UNK sp28;
    M2C_UNK sp8;
    M2C_UNK *var_r30_4;
    M2C_UNK *var_r8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_ret;
    f32 var_f31;
    f32 var_f31_2;
    f32 var_f31_3;
    f32 var_f31_4;
    f32 var_f31_5;
    f32 var_f31_6;
    f32 var_f31_7;
    s16 temp_r0_3;
    s16 temp_r0_9;
    s16 temp_r3_11;
    s32 temp_r0_2;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_8;
    s32 temp_r29;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r4_4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 temp_r5_5;
    s32 temp_r5_7;
    s32 var_r30;
    s32 var_r30_2;
    s32 var_r30_3;
    s32 var_r30_5;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r9;
    s8 var_r10;
    u16 temp_r6_4;
    u16 temp_r6_5;
    u16 temp_r6_6;
    u16 temp_r6_7;
    u32 *temp_r3;
    u32 *temp_r3_18;
    u32 *temp_r6;
    u32 *temp_r7;
    u32 *temp_r7_2;
    u32 *temp_r7_3;
    u32 *temp_r7_4;
    u32 temp_r0;
    u32 temp_r30;
    u32 temp_r3_10;
    u32 temp_r3_14;
    u32 temp_r3_15;
    u32 temp_r3_16;
    u32 temp_r3_17;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 var_r0;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r3_12;
    u8 temp_r3_13;
    u8 temp_r4_5;
    u8 temp_r5_6;
    u8 *temp_r6_2;
    u8 *temp_r6_3;
    u8 *var_r4_3;
    u8 *var_r7;

    temp_r3 = M2C_FIELD(arg0, u32 **, 0x2CC);
    __typeof__(fn_80196640(var_r30 + 0x10100020, 0x44, 0x4A, 3)) __m2c_bw1;
    if (temp_r3 == NULL) {
        goto block_6;
    }
    if ((u32) *temp_r3 == 0U) {
        goto block_6;
    }
    temp_r3_2 = fn_8_7CC0();
    if (temp_r3_2 <= (s32) lbl_7_bss_18) {
        goto block_4;
    }
    lbl_7_bss_18 = temp_r3_2;
block_4:
    M2C_FIELD(arg0, s32 *, 0xB0) = fn_8_40D0(M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x2CC), u32 *, 0), 0);
    temp_r6 = M2C_FIELD(arg0, u32 **, 0x2CC);
    if ((s32) M2C_FIELD(arg0, s32 *, 0xB0) < (s32) (M2C_FIELD((M2C_FIELD(temp_r6, s32 *, 0x10) + (M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) * 0x10)), s16 *, 2) - 1)) {
        goto block_6;
    }
    fn_8_4144(M2C_FIELD(temp_r6, u32 *, 0), 0, 0);
    fn_8_4174(M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x2CC), u32 *, 0), 0, 0);
    M2C_FIELD(arg0, s32 *, 0xC8) = 1;
block_6:
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) (M2C_FIELD(arg0, f32 *, 0x70) + lbl_80385B00);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x7C);
    if (temp_f2 == lbl_7_rodata_1BC) {
        goto block_9;
    }
    temp_f0 = temp_f2 - lbl_80385B00;
    M2C_FIELD(arg0, f32 *, 0x7C) = temp_f0;
    if (!(temp_f0 < lbl_7_rodata_1BC)) {
        goto block_9;
    }
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) lbl_7_rodata_1BC;
block_9:
    if ((s32) M2C_FIELD(arg0, s32 *, 0xC8) != 1) {
        goto block_12;
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x74) + (lbl_80385B00 / lbl_7_rodata_288);
    M2C_FIELD(arg0, f32 *, 0x74) = temp_f1;
    if (!(temp_f1 > lbl_7_rodata_1B4)) {
        goto block_12;
    }
    M2C_FIELD(arg0, f32 *, 0x74) = (f32) lbl_7_rodata_1B4;
block_12:
    temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x80) + (s32) (lbl_7_rodata_28C * (lbl_7_rodata_290 / lbl_80385AF8));
    M2C_FIELD(arg0, s32 *, 0x80) = temp_r3_3;
    temp_ret = fn_8015EFD0(temp_r3_3);
    M2C_FIELD(arg0, f32 *, 0x78) = (f32) ((lbl_7_rodata_270 * temp_ret) + lbl_7_rodata_270);
    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    if (temp_r0 > 0x13U) {
        goto block_210;
    }
    switch (temp_r0);                               /* switch 1; jump table: jumptable_7_data_C94 */
case 0:                                             /* switch 1 */
    if (fn_8001AF34() != 0) {
        goto block_213;
    }
    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 4) == 0) {
        goto block_17;
    }
    if (fn_800A0E4C(0x42U, 0U) == 0) {
        goto block_213;
    }
block_17:
    temp_r4 = (u32) (u64) fn_8000EA2C(0U, 0U, 0U);
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1E) == 0) {
        goto block_19;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 1U;
    goto block_210;
block_19:
    fn_80067F84((u32) &lbl_802995E0, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    temp_ret_2 = fn_80016ED0(1U);
    fn_80067F84(temp_ret_2, (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    fn_801050A4();
    fn_80044770();
    fn_8005760C();
    fn_800714F8();
    var_r30 = 0;
loop_20:
    __m2c_bw1 = (fn_80196640(var_r30 + 0x10100020, 0x44, 0x4A, 3));
    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
    var_r30 += 1;
    if (var_r30 < 5) {
        goto loop_20;
    }
    M2C_FIELD(arg0, s8 *, 0xA8) = 1;
    M2C_FIELD(lbl_7_bss_10, s8 *, 0xA9) = 0;
    M2C_FIELD(lbl_7_bss_10, u8 *, 0xAA) = 1U;
    fn_801F7320((u32) &sp28, (u32) &lbl_7_rodata_294, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    lbl_80386148 = 1;
    fn_800C4AF0((s32) &sp28);
    M2C_FIELD(arg0, s32 *, 0x48) = fn_80017B64();
    fn_800C53EC(M2C_FIELD(arg0, s32 *, 0x48), (s32) &fn_7_7D94);
    fn_800C53EC(M2C_FIELD(arg0, s32 *, 0x48), (s32) &fn_7_7D94);
    M2C_FIELD(arg0, u32 *, 0x34) = 3U;
    goto block_210;
case 1:                                             /* switch 1 */
    fn_80067F84((u32) &jumptable_7_data_C94, (u32) (*( u64 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    temp_ret_3 = fn_80016ED0(1U);
    fn_80067F84(temp_ret_3, (u32) (u64) temp_ret_3, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    fn_801050A4();
    fn_80044770();
    fn_8005760C();
    fn_800714F8();
    M2C_FIELD(lbl_7_bss_10, s8 *, 0xA9) = 0;
    M2C_FIELD(lbl_7_bss_10, u8 *, 0xAA) = 2U;
    fn_801F7320((u32) &sp8, (u32) &lbl_7_rodata_294, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    lbl_80386148 = 1;
    fn_800C4AF0((s32) &sp8);
    M2C_FIELD(arg0, s32 *, 0x48) = fn_80017B64();
    fn_800C53EC(M2C_FIELD(arg0, s32 *, 0x48), (s32) &fn_7_7D94);
    fn_800C53EC(M2C_FIELD(arg0, s32 *, 0x48), (s32) &fn_7_7D94);
    M2C_FIELD(arg0, u32 *, 0x34) = 2U;
    goto block_210;
case 2:                                             /* switch 1 */
    if ((s8) M2C_FIELD(arg0, u8 *, 0xA9) == 0) {
        goto block_210;
    }
    M2C_FIELD(arg0, u32 **, 0x2CC) = (u32 *) (lbl_7_bss_10 + 0x2D0);
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_7_rodata_1BC;
    fn_8_4E04(M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x2CC), u32 *, 0), lbl_7_bss_10);
    var_r30_2 = 2;
    M2C_FIELD(arg0, s32 *, 0xC8) = 2;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) > 5U) {
        goto block_26;
    }
    var_r30_2 = 0;
block_26:
    M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) = var_r30_2;
    temp_r7 = M2C_FIELD(arg0, u32 **, 0x2CC);
    fn_8_4144(M2C_FIELD(temp_r7, u32 *, 0), 0, *(M2C_FIELD(temp_r7, s32 *, 0x10) + (M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) * 0x10)) - 1, 0, temp_r7);
    fn_8_4174(M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x2CC), u32 *, 0), 0, 0);
    M2C_FIELD(arg0, s32 *, 0xB0) = (s32) (*(M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x2CC), s32 *, 0x10) + (M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) * 0x10)) - 1);
    M2C_FIELD(arg0, s32 *, 0xC8) = 0;
    if (var_r30_2 != 0) {
        goto block_28;
    }
    M2C_FIELD(arg0, f32 *, 0x74) = (f32) lbl_7_rodata_1BC;
block_28:
    M2C_FIELD(arg0, u32 *, 0x34) = 0xBU;
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_7_rodata_1BC;
    goto block_210;
case 3:                                             /* switch 1 */
    if ((s8) M2C_FIELD(arg0, u8 *, 0xA9) == 0) {
        goto block_210;
    }
    M2C_FIELD(arg0, u32 **, 0x2CC) = (u32 *) (lbl_7_bss_10 + 0x2D0);
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_7_rodata_1BC;
    fn_8_4E04(M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x2CC), u32 *, 0), lbl_7_bss_10);
    M2C_FIELD(arg0, s32 *, 0xC8) = 2;
    M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) = 0;
    temp_r7_2 = M2C_FIELD(arg0, u32 **, 0x2CC);
    fn_8_4144(M2C_FIELD(temp_r7_2, u32 *, 0), 0, *(M2C_FIELD(temp_r7_2, s32 *, 0x10) + (M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) * 0x10)) - 1, 0, temp_r7_2);
    fn_8_4174(M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x2CC), u32 *, 0), 0, 0);
    M2C_FIELD(arg0, s32 *, 0xB0) = (s32) (*(M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x2CC), s32 *, 0x10) + (M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) * 0x10)) - 1);
    M2C_FIELD(arg0, s32 *, 0xC8) = 0;
    M2C_FIELD(arg0, f32 *, 0x74) = (f32) lbl_7_rodata_1BC;
    M2C_FIELD(arg0, u32 *, 0x34) = 4U;
    goto block_210;
case 4:                                             /* switch 1 */
    if ((s32) M2C_FIELD(arg0, s32 *, 0xC8) != 1) {
        goto block_210;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 5U;
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_7_rodata_1BC;
    goto block_210;
case 5:                                             /* switch 1 */
    if (!(M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x1100)) {
        goto block_35;
    }
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_7_rodata_2A4;
    return;
block_35:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x70) != lbl_7_rodata_2A4) {
        goto block_37;
    }
    M2C_FIELD(arg0, f32 *, 0x218) = (f32) lbl_7_rodata_1B4;
    M2C_FIELD(arg0, u32 *, 0x34) = 6U;
block_37:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x70) != lbl_7_rodata_228) {
        goto block_45;
    }
    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_7_rodata_1B4;
    var_f31 = (M2C_FIELD(arg0, f32 *, 0x70) - lbl_7_rodata_228) / lbl_7_rodata_2A8;
    if (!(var_f31 > lbl_7_rodata_1B4)) {
        goto block_40;
    }
    var_f31 = lbl_7_rodata_1B4;
block_40:
    M2C_FIELD(arg0, f32 *, 0x218) = (f32) (((lbl_7_rodata_1B4 - var_f31) * (f32) fabs(fn_8015EFD0((s32) (lbl_7_rodata_2AC * var_f31)))) + lbl_7_rodata_1B4);
    if ((s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C8), s16 *, 0x6E) & 0xE) != 0xE) {
        goto block_44;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x268) != 0) {
        goto block_43;
    }
    fn_8018A7C0(0xEU, 5U, 0U, 0U, (u32) &sp288, lbl_7_rodata_1B4);
block_43:
    M2C_FIELD(arg0, u8 *, 0x268) = 1U;
    goto block_45;
block_44:
    M2C_FIELD(arg0, u8 *, 0x268) = 0U;
block_45:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x70) != lbl_7_rodata_2B0) {
        goto block_51;
    }
    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_7_rodata_1B4;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x26F) != 0) {
        goto block_48;
    }
    fn_8018A7C0(0xEU, 4U, 0U, 0U, (u32) &sp264, lbl_7_rodata_1B4);
    M2C_FIELD(arg0, u8 *, 0x26F) = (u8) (-(((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C8), s16 *, 0x6E) >> 3U) & 1) + 2);
block_48:
    var_f31_2 = (M2C_FIELD(arg0, f32 *, 0x70) - lbl_7_rodata_2B0) / lbl_7_rodata_2A8;
    if (!(var_f31_2 > lbl_7_rodata_1B4)) {
        goto block_50;
    }
    var_f31_2 = lbl_7_rodata_1B4;
block_50:
    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) (((lbl_7_rodata_1B4 - var_f31_2) * (f32) fabs(fn_8015EFD0((s32) (lbl_7_rodata_2AC * var_f31_2)))) + lbl_7_rodata_1B4);
block_51:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x70) != lbl_7_rodata_2B4) {
        goto block_57;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x26E) != 0) {
        goto block_54;
    }
    fn_8018A7C0(0xEU, 4U, 0U, 0U, (u32) &sp240, lbl_7_rodata_1B4);
    M2C_FIELD(arg0, u8 *, 0x26E) = (u8) (-(((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C8), s16 *, 0x6E) >> 2U) & 1) + 2);
block_54:
    M2C_FIELD(arg0, f32 *, 0x98) = (f32) lbl_7_rodata_1B4;
    var_f31_3 = (M2C_FIELD(arg0, f32 *, 0x70) - lbl_7_rodata_2B4) / lbl_7_rodata_2A8;
    if (!(var_f31_3 > lbl_7_rodata_1B4)) {
        goto block_56;
    }
    var_f31_3 = lbl_7_rodata_1B4;
block_56:
    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) (((lbl_7_rodata_1B4 - var_f31_3) * (f32) fabs(fn_8015EFD0((s32) (lbl_7_rodata_2AC * var_f31_3)))) + lbl_7_rodata_1B4);
block_57:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x70) != lbl_7_rodata_2B8) {
        goto block_63;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x26D) != 0) {
        goto block_60;
    }
    fn_8018A7C0(0xEU, 4U, 0U, 0U, (u32) &sp21C, lbl_7_rodata_1B4);
    M2C_FIELD(arg0, u8 *, 0x26D) = (u8) (-(((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C8), s16 *, 0x6E) >> 1U) & 1) + 2);
block_60:
    M2C_FIELD(arg0, f32 *, 0x94) = (f32) lbl_7_rodata_1B4;
    var_f31_4 = (M2C_FIELD(arg0, f32 *, 0x70) - lbl_7_rodata_2B8) / lbl_7_rodata_2A8;
    if (!(var_f31_4 > lbl_7_rodata_1B4)) {
        goto block_62;
    }
    var_f31_4 = lbl_7_rodata_1B4;
block_62:
    M2C_FIELD(arg0, f32 *, 0x98) = (f32) (((lbl_7_rodata_1B4 - var_f31_4) * (f32) fabs(fn_8015EFD0((s32) (lbl_7_rodata_2AC * var_f31_4)))) + lbl_7_rodata_1B4);
block_63:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x70) != lbl_7_rodata_2A8) {
        goto block_210;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x26C) != 0) {
        goto block_66;
    }
    M2C_FIELD(arg0, u8 *, 0x26C) = 1U;
block_66:
    var_f31_5 = (M2C_FIELD(arg0, f32 *, 0x70) - lbl_7_rodata_2A8) / lbl_7_rodata_2A8;
    if (!(var_f31_5 > lbl_7_rodata_1B4)) {
        goto block_68;
    }
    var_f31_5 = lbl_7_rodata_1B4;
block_68:
    M2C_FIELD(arg0, f32 *, 0x94) = (f32) (((lbl_7_rodata_1B4 - var_f31_5) * (f32) fabs(fn_8015EFD0((s32) (lbl_7_rodata_2AC * var_f31_5)))) + lbl_7_rodata_1B4);
    goto block_210;
case 6:                                             /* switch 1 */
    temp_r4_2 = M2C_FIELD(arg0, u32 *, 0x6C);
    if (temp_r4_2 > 0xAU) {
        goto block_123;
    }
    switch (temp_r4_2);                             /* switch 2; jump table: jumptable_7_data_C68 */
case 0:                                             /* switch 2 */
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x238);
    M2C_FIELD(arg0, s32 *, 0x238) = (s32) (temp_r5 + 1);
    if (((temp_r5 + 1) % (lbl_80385AF4 / 10)) != 0) {
        goto block_73;
    }
    fn_8018A7C0(0xEU, 7U, 0U, 0U, (u32) &sp1F8, lbl_7_rodata_1B4);
block_73:
    temp_r0_2 = ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C8), s32 *, 0x68) / (s32) lbl_80385AF4) + M2C_FIELD(arg0, s32 *, 0x234) + 1;
    M2C_FIELD(arg0, s32 *, 0x234) = temp_r0_2;
    temp_r3_4 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C8), s32 *, 0x68);
    if (temp_r0_2 < temp_r3_4) {
        goto block_123;
    }
    M2C_FIELD(arg0, s32 *, 0x234) = temp_r3_4;
    M2C_FIELD(arg0, u32 *, 0x6C) = (u32) (M2C_FIELD(arg0, u32 *, 0x6C) + 1);
    goto block_123;
case 1:                                             /* switch 2 */
    temp_r5_2 = M2C_FIELD(arg0, s32 *, 0x238);
    M2C_FIELD(arg0, s32 *, 0x238) = (s32) (temp_r5_2 + 1);
    if (((temp_r5_2 + 1) % (lbl_80385AF4 / 10)) != 0) {
        goto block_77;
    }
    fn_8018A7C0(0xEU, 7U, 0U, 0U, (u32) &sp1D4, lbl_7_rodata_1B4);
block_77:
    temp_r3_5 = M2C_FIELD(arg0, s32 *, 0x240);
    if (temp_r3_5 <= 0) {
        goto block_79;
    }
    var_r5 = 1;
    goto block_80;
block_79:
    var_r5 = temp_r3_5 >> 0x1F;
block_80:
    temp_r29 = (temp_r3_5 / (s32) lbl_80385AF4) + var_r5;
    temp_ret_4 = fn_801F6038(temp_r3_5, (s32) &lbl_80385AF4);
    temp_r4_3 = (u32) (u64) temp_ret_4;
    temp_r30 = temp_ret_4;
    temp_r3_6 = M2C_FIELD(arg0, s32 *, 0x244) + temp_r29;
    M2C_FIELD(arg0, s32 *, 0x244) = temp_r3_6;
    if (fn_801F6038(temp_r3_6, (s32) temp_r4_3) < (s32) temp_r30) {
        goto block_123;
    }
    M2C_FIELD(arg0, s32 *, 0x244) = (s32) M2C_FIELD(arg0, s32 *, 0x240);
    M2C_FIELD(arg0, u32 *, 0x6C) = (u32) (M2C_FIELD(arg0, u32 *, 0x6C) + 1);
    goto block_123;
case 2:                                             /* switch 2 */
    M2C_FIELD(arg0, u32 *, 0x6C) = (u32) (temp_r4_2 + 1);
    goto block_123;
case 3:                                             /* switch 2 */
    temp_r5_3 = M2C_FIELD(arg0, s32 *, 0x238);
    M2C_FIELD(arg0, s32 *, 0x238) = (s32) (temp_r5_3 + 1);
    if (((temp_r5_3 + 1) % (lbl_80385AF4 / 10)) != 0) {
        goto block_85;
    }
    fn_8018A7C0(0xEU, 7U, 0U, 0U, (u32) &sp1B0, lbl_7_rodata_1B4);
block_85:
    temp_r6_2 = &lbl_802995E0 + 0x2C;
    temp_r3_7 = M2C_FIELD(arg0, s32 *, 0x250) + (((s16) *(temp_r6_2 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) * 2)) / (s32) lbl_80385AF4) + 1);
    M2C_FIELD(arg0, s32 *, 0x250) = temp_r3_7;
    temp_r0_3 = *(temp_r6_2 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) * 2));
    if (temp_r3_7 < temp_r0_3) {
        goto block_123;
    }
    M2C_FIELD(arg0, s32 *, 0x250) = (s32) temp_r0_3;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x250) < (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10C), s32 *, 8)) {
        goto block_90;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x269) != 0) {
        goto block_89;
    }
    fn_8018A7C0(0xEU, 6U, 0U, 0U, (u32) &sp18C, lbl_7_rodata_1B4);
block_89:
    M2C_FIELD(arg0, u8 *, 0x269) = 1U;
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_7_rodata_1BC;
    M2C_FIELD(arg0, u32 *, 0x6C) = 0xAU;
    goto block_123;
block_90:
    M2C_FIELD(arg0, u32 *, 0x6C) = (u32) (M2C_FIELD(arg0, u32 *, 0x6C) + 1);
    goto block_123;
case 10:                                            /* switch 2 */
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x70);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1_3 != lbl_7_rodata_2A8) {
        goto block_93;
    }
    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_7_rodata_1B4;
    M2C_FIELD(arg0, u32 *, 0x6C) = 5U;
    goto block_123;
block_93:
    var_f31_6 = temp_f1_3 / lbl_7_rodata_2A8;
    if (!(var_f31_6 > lbl_7_rodata_1B4)) {
        goto block_95;
    }
    var_f31_6 = lbl_7_rodata_1B4;
block_95:
    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) (((lbl_7_rodata_1B4 - var_f31_6) * (f32) fabs(fn_8015EFD0((s32) (lbl_7_rodata_2AC * var_f31_6)))) + lbl_7_rodata_1B4);
    goto block_123;
case 4:                                             /* switch 2 */
    M2C_FIELD(arg0, u32 *, 0x6C) = (u32) (temp_r4_2 + 1);
    goto block_123;
case 5:                                             /* switch 2 */
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) == 4) {
        goto block_106;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) >= 4) {
        goto block_101;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) >= 1) {
        goto block_102;
    }
    goto block_106;
block_101:
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) >= 9) {
        goto block_106;
    }
block_102:
    temp_r5_4 = M2C_FIELD(arg0, s32 *, 0x238);
    M2C_FIELD(arg0, s32 *, 0x238) = (s32) (temp_r5_4 + 1);
    if (((temp_r5_4 + 1) % (lbl_80385AF4 / 10)) != 0) {
        goto block_104;
    }
    fn_8018A7C0(0xEU, 7U, 0U, 0U, (u32) &sp168, lbl_7_rodata_1B4);
block_104:
    temp_r0_4 = ((s32) M2C_FIELD(arg0, s32 *, 0x260) / (s32) lbl_80385AF4) + M2C_FIELD(arg0, s32 *, 0x264) + 1;
    M2C_FIELD(arg0, s32 *, 0x264) = temp_r0_4;
    temp_r4_4 = M2C_FIELD(arg0, s32 *, 0x260);
    if (temp_r0_4 < temp_r4_4) {
        goto block_123;
    }
    M2C_FIELD(arg0, s32 *, 0x264) = temp_r4_4;
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_7_rodata_1BC;
    M2C_FIELD(arg0, u32 *, 0x6C) = (u32) (M2C_FIELD(arg0, u32 *, 0x6C) + 1);
    goto block_123;
block_106:
    M2C_FIELD(arg0, u32 *, 0x6C) = (u32) (M2C_FIELD(arg0, u32 *, 0x6C) + 1);
    goto block_123;
case 6:                                             /* switch 2 */
    if ((s32) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) != 1) {
        goto block_109;
    }
    M2C_FIELD(arg0, u32 *, 0x6C) = (u32) (temp_r4_2 + 1);
    goto block_123;
block_109:
    temp_r5_5 = M2C_FIELD(arg0, s32 *, 0x238);
    M2C_FIELD(arg0, s32 *, 0x238) = (s32) (temp_r5_5 + 1);
    if (((temp_r5_5 + 1) % (lbl_80385AF4 / 10)) != 0) {
        goto block_111;
    }
    fn_8018A7C0(0xEU, 7U, 0U, 0U, (u32) &sp144, lbl_7_rodata_1B4);
block_111:
    temp_r0_5 = M2C_FIELD(arg0, s32 *, 0x25C) + (((s32) M2C_FIELD(&lbl_802995E0, s32 *, 0x28) / (s32) lbl_80385AF4) + 1);
    M2C_FIELD(arg0, s32 *, 0x25C) = temp_r0_5;
    if (temp_r0_5 < (s32) M2C_FIELD(&lbl_802995E0, s32 *, 0x28)) {
        goto block_123;
    }
    M2C_FIELD(arg0, s32 *, 0x25C) = (s32) M2C_FIELD(&lbl_802995E0, s32 *, 0x28);
    M2C_FIELD(arg0, u32 *, 0x6C) = (u32) (M2C_FIELD(arg0, u32 *, 0x6C) + 1);
    goto block_123;
case 7:                                             /* switch 2 */
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x70);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1_4 != lbl_7_rodata_2BC) {
        goto block_119;
    }
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_7_rodata_1BC;
    temp_r5_6 = M2C_FIELD(arg0, u8 *, 0x26B);
    temp_r0_6 = M2C_FIELD(arg0, u8 *, 0x26A);
    if ((s32) ((s8) temp_r5_6 + 1) < (s8) temp_r0_6) {
        goto block_118;
    }
    if ((s8) temp_r5_6 >= (s8) temp_r0_6) {
        goto block_117;
    }
    fn_8018A7C0(0xEU, 8U, 0U, 0U, (u32) &sp120, lbl_7_rodata_1B4);
block_117:
    M2C_FIELD(arg0, u8 *, 0x26B) = (u8) M2C_FIELD(arg0, u8 *, 0x26A);
    M2C_FIELD(arg0, f32 *, 0x220) = (f32) lbl_7_rodata_1B4;
    M2C_FIELD(arg0, u32 *, 0x6C) = (u32) (M2C_FIELD(arg0, u32 *, 0x6C) + 1);
    goto block_123;
block_118:
    M2C_FIELD(arg0, u8 *, 0x26B) = (u8) (temp_r5_6 + 1);
    fn_8018A7C0(0xEU, 8U, 0U, 0U, (u32) &spFC, lbl_7_rodata_1B4);
    goto block_123;
block_119:
    var_f31_7 = lbl_7_rodata_2BC - temp_f1_4;
    if (!(var_f31_7 > lbl_7_rodata_1B4)) {
        goto block_121;
    }
    var_f31_7 = lbl_7_rodata_1B4;
block_121:
    M2C_FIELD(arg0, f32 *, 0x220) = (f32) (((lbl_7_rodata_1B4 - var_f31_7) * (f32) fabs(fn_8015EFD0((s32) (lbl_7_rodata_2AC * var_f31_7)))) + lbl_7_rodata_1B4);
    goto block_123;
case 8:                                             /* switch 2 */
    M2C_FIELD(arg0, f32 *, 0x220) = (f32) lbl_7_rodata_1B4;
    M2C_FIELD(arg0, u32 *, 0x34) = 7U;
block_123:
    if (!(M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x1100)) {
        goto block_210;
    }
    M2C_FIELD(arg0, s32 *, 0x234) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C8), s32 *, 0x68);
    M2C_FIELD(arg0, s32 *, 0x244) = (s32) M2C_FIELD(arg0, s32 *, 0x240);
    M2C_FIELD(arg0, s32 *, 0x250) = (s32) M2C_FIELD((&lbl_802995E0 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) * 2)), s16 *, 0x2C);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x250) < (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10C), s32 *, 8)) {
        goto block_126;
    }
    M2C_FIELD(arg0, u8 *, 0x269) = 1U;
    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_7_rodata_1B4;
block_126:
    M2C_FIELD(arg0, s32 *, 0x264) = (s32) M2C_FIELD(arg0, s32 *, 0x260);
    M2C_FIELD(arg0, s32 *, 0x25C) = (s32) M2C_FIELD(&lbl_802995E0, s32 *, 0x28);
    M2C_FIELD(arg0, u8 *, 0x26B) = (u8) M2C_FIELD(arg0, u8 *, 0x26A);
    M2C_FIELD(arg0, f32 *, 0x220) = (f32) lbl_7_rodata_1B4;
    M2C_FIELD(arg0, u32 *, 0x6C) = 8U;
    M2C_FIELD(arg0, u32 *, 0x34) = 7U;
    goto block_210;
case 7:                                             /* switch 1 */
    if ((s8) M2C_FIELD(arg0, u8 *, 0x270) == 0) {
        goto block_130;
    }
    if (fn_800C3AB8(M2C_FIELD(arg0, s32 *, 0x58)) == 0U) {
        goto block_133;
    }
    M2C_FIELD(arg0, u8 *, 0x270) = 0U;
    goto block_133;
block_130:
    temp_r0_7 = M2C_FIELD(arg0, u8 *, 0x271) + 1;
    M2C_FIELD(arg0, u8 *, 0x271) = temp_r0_7;
    temp_r6_3 = (u8 *)&lbl_7_data_954 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) * 0x18);
    if ((s8) temp_r0_7 >= (s8) M2C_FIELD(temp_r6_3, u8 *, 1)) {
        goto block_132;
    }
    fn_800C3BDC((void *) M2C_FIELD(arg0, s32 *, 0x58), (s32) *(M2C_FIELD((temp_r6_3 + ((s8) M2C_FIELD(arg0, u8 *, 0xA6) * 4)), s32 *, 4) + ((s8) M2C_FIELD(arg0, u8 *, 0x271) * 4)), (s32) *((u8 *)&lbl_7_data_77C + M2C_FIELD(&lbl_802A2B60, u8 *, 0x140)));
    M2C_FIELD(arg0, u8 *, 0x270) = 1U;
    goto block_133;
block_132:
    M2C_FIELD(arg0, u32 *, 0x34) = 8U;
    M2C_FIELD(arg0, u8 *, 0x271) = -1U;
block_133:
    if (!(M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x1100)) {
        goto block_210;
    }
    fn_800C3AF8(M2C_FIELD(arg0, s32 *, 0x58));
    M2C_FIELD(arg0, u32 *, 0x34) = 9U;
    goto block_210;
case 8:                                             /* switch 1 */
    if (!(M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x1100)) {
        goto block_210;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 9U;
    goto block_210;
case 9:                                             /* switch 1 */
    temp_r3_8 = fn_8001B7E4();
    M2C_FIELD(arg0, u32 *, 0x60) = temp_r3_8;
    if (temp_r3_8 == 0U) {
        goto block_141;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x274) != 0) {
        goto block_140;
    }
    fn_8018A7C0(0xEU, 0xBU, 0U, 0U, (u32) &spD8, lbl_7_rodata_1B4);
    M2C_FIELD(arg0, u8 *, 0x274) = 1U;
block_140:
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_7_rodata_1BC;
    M2C_FIELD(arg0, u32 *, 0x34) = 0xAU;
    goto block_210;
block_141:
    fn_8001B30C();
    if ((s32) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) == 2) {
        goto block_143;
    }
    goto block_146;
block_143:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) < 9U) {
        goto block_145;
    }
    fn_7_8FE0(arg0);
    M2C_FIELD(arg0, u32 *, 0x34) = 1U;
    goto block_210;
block_145:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x11U;
    goto block_210;
block_146:
    var_r0 = 0xF;
    if (fn_8001C7CC((s32) (&lbl_802995E0 + 0x6E)) != -2) {
        goto block_148;
    }
    var_r0 = 0x11;
block_148:
    M2C_FIELD(arg0, u32 *, 0x34) = var_r0;
    goto block_210;
case 10:                                            /* switch 1 */
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x70) != lbl_7_rodata_2B4) {
        goto block_210;
    }
    if (!(M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100)) {
        goto block_210;
    }
    fn_8018A7C0(0xEU, 1U, 0U, 0U, (u32) &spB4, lbl_7_rodata_1B4);
    M2C_FIELD(arg0, u32 *, 0x34) = 9U;
    goto block_210;
case 15:                                            /* switch 1 */
    M2C_FIELD(arg0, u32 *, 0x5C) = fn_800C5590((u32) arg0, M2C_FIELD(arg0, u32 *, 0x210), 0U, 0xEU, 1U, 2U);
    M2C_FIELD(arg0, u32 *, 0x34) = 0x11U;
    goto block_210;
case 11:                                            /* switch 1 */
    if ((s32) M2C_FIELD(arg0, s32 *, 0xC8) != 1) {
        goto block_210;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 0xCU;
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_7_rodata_1BC;
    M2C_FIELD(arg0, f32 *, 0x224) = (f32) lbl_7_rodata_1BC;
    M2C_FIELD(arg0, f32 *, 0x228) = (f32) lbl_7_rodata_1B4;
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1E) != 0) {
        goto block_156;
    }
    fn_8018A7C0(0xEU, 0U, 0U, 0U, (u32) &sp90, lbl_7_rodata_1B4);
block_156:
    var_r4 = 1;
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1E) == 0) {
        goto block_158;
    }
    var_r4 = 3;
block_158:
    fn_8009F818(M2C_FIELD(arg0, s32 *, 0x2FC), var_r4);
    fn_80177F4C(arg0 + 0x300, M2C_ERROR(/* Read from unset register $r3 */));
    M2C_FIELD(arg0, s32 *, 0x2F8) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), u16 *, 4);
    M2C_FIELD(arg0, u32 *, 0x318) = 0U;
    goto block_210;
case 12:                                            /* switch 1 */
    var_r30_3 = 0;
    temp_r3_9 = fn_801EFB1C((f32) M2C_FIELD(arg0, u32 *, 0x318) + lbl_80385B00, (f32) lbl_7_rodata_2C8);
    M2C_FIELD(arg0, u32 *, 0x318) = temp_r3_9;
    temp_r6_4 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), u16 *, 4);
    if (temp_r3_9 < temp_r6_4) {
        goto block_161;
    }
    temp_f2_2 = (f32) M2C_FIELD(arg0, u32 *, 0x318);
    M2C_FIELD(arg0, u32 *, 0x318) = fn_801EFB1C((temp_f2_2 + lbl_80385B00) - (f32) temp_r6_4, temp_f2_2);
    var_r30_3 = 1;
block_161:
    if (var_r30_3 == 0) {
        goto block_210;
    }
    var_r4_2 = 2;
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1E) == 0) {
        goto block_164;
    }
    var_r4_2 = 4;
block_164:
    fn_8009F818(M2C_FIELD(arg0, s32 *, 0x2FC), var_r4_2);
    fn_80177F4C(arg0 + 0x300, M2C_ERROR(/* Read from unset register $r3 */));
    M2C_FIELD(arg0, s32 *, 0x2F8) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), u16 *, 4);
    M2C_FIELD(arg0, u32 *, 0x318) = 0U;
    M2C_FIELD(arg0, u32 *, 0x34) = 0xDU;
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_7_rodata_1BC;
    goto block_210;
case 13:                                            /* switch 1 */
    temp_r3_10 = fn_801EFB1C((f32) M2C_FIELD(arg0, u32 *, 0x318) + lbl_80385B00, (f32) lbl_7_rodata_2C8);
    M2C_FIELD(arg0, u32 *, 0x318) = temp_r3_10;
    temp_r6_5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), u16 *, 4);
    if (temp_r3_10 < temp_r6_5) {
        goto block_167;
    }
    temp_f2_3 = (f32) M2C_FIELD(arg0, u32 *, 0x318);
    M2C_FIELD(arg0, u32 *, 0x318) = fn_801EFB1C((temp_f2_3 + lbl_80385B00) - (f32) temp_r6_5, temp_f2_3);
block_167:
    temp_r4_5 = M2C_FIELD(arg0, u8 *, 0x272);
    if ((s8) temp_r4_5 >= (s8) M2C_FIELD(arg0, u8 *, 0x273)) {
        goto block_170;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x70) != lbl_7_rodata_288) {
        goto block_170;
    }
    M2C_FIELD(arg0, u8 *, 0x272) = (u8) (temp_r4_5 + 1);
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_7_rodata_1BC;
block_170:
    var_r30_4 = &lbl_802995E0;
    var_r7 = arg0;
    var_r8 = &lbl_802995E0;
    var_r9 = 0;
    var_r10 = 0;
    goto loop_177;
block_171:
    temp_f0_2 = (lbl_7_rodata_2C0 * lbl_80385B00) + M2C_FIELD(var_r7, f32 *, 0x2A0);
    M2C_FIELD(var_r7, f32 *, 0x2A0) = temp_f0_2;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f0_2 != lbl_7_rodata_1B4) {
        goto block_173;
    }
    M2C_FIELD(var_r7, f32 *, 0x2A0) = (f32) lbl_7_rodata_1B4;
block_173:
    temp_r0_8 = ((s16) M2C_FIELD(var_r8, s16 *, 0x2C) / (s32) lbl_80385AF4) + M2C_FIELD(var_r7, s32 *, 0x278) + 1;
    M2C_FIELD(var_r7, s32 *, 0x278) = temp_r0_8;
    temp_r3_11 = M2C_FIELD(var_r8, s16 *, 0x2C);
    if (temp_r0_8 < temp_r3_11) {
        goto block_175;
    }
    M2C_FIELD(var_r7, s32 *, 0x278) = (s32) temp_r3_11;
    goto block_176;
block_175:
    var_r10 = 1;
block_176:
    var_r7 += 4;
    var_r8 += 2;
    var_r9 += 1;
loop_177:
    if (var_r9 < (s8) M2C_FIELD(arg0, u8 *, 0x272)) {
        goto block_171;
    }
    if (var_r10 == 0) {
        goto block_181;
    }
    temp_r5_7 = M2C_FIELD(arg0, s32 *, 0x238);
    M2C_FIELD(arg0, s32 *, 0x238) = (s32) (temp_r5_7 + 1);
    if (((temp_r5_7 + 1) % (lbl_80385AF4 / 10)) != 0) {
        goto block_181;
    }
    fn_8018A7C0(0xEU, 7U, 0U, 0U, (u32) &sp6C, lbl_7_rodata_1B4);
block_181:
    if (M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100) {
        goto block_184;
    }
    temp_r3_12 = M2C_FIELD(arg0, u8 *, 0x272);
    if ((s8) temp_r3_12 < (s8) M2C_FIELD(arg0, u8 *, 0x273)) {
        goto block_210;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((f32) M2C_FIELD((arg0 + ((s8) temp_r3_12 * 4)), s32 *, 0x274) != lbl_7_rodata_1B4) {
        goto block_210;
    }
block_184:
    var_r4_3 = arg0;
    var_r5_2 = 0;
    goto loop_186;
block_185:
    M2C_FIELD(var_r4_3, f32 *, 0x2A0) = (f32) lbl_7_rodata_1B4;
    var_r5_2 += 1;
    temp_r0_9 = M2C_FIELD(var_r30_4, s16 *, 0x2C);
    var_r30_4 += 2;
    M2C_FIELD(var_r4_3, s32 *, 0x278) = (s32) temp_r0_9;
    var_r4_3 += 4;
loop_186:
    temp_r3_13 = M2C_FIELD(arg0, u8 *, 0x273);
    if (var_r5_2 < (s8) temp_r3_13) {
        goto block_185;
    }
    M2C_FIELD(arg0, u8 *, 0x272) = temp_r3_13;
    M2C_FIELD(arg0, u32 *, 0x34) = 0xEU;
    goto block_210;
case 14:                                            /* switch 1 */
    temp_r3_14 = fn_801EFB1C((f32) M2C_FIELD(arg0, u32 *, 0x318) + lbl_80385B00, (f32) lbl_7_rodata_2C8);
    M2C_FIELD(arg0, u32 *, 0x318) = temp_r3_14;
    temp_r6_6 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), u16 *, 4);
    if (temp_r3_14 < temp_r6_6) {
        goto block_190;
    }
    temp_f2_4 = (f32) M2C_FIELD(arg0, u32 *, 0x318);
    M2C_FIELD(arg0, u32 *, 0x318) = fn_801EFB1C((temp_f2_4 + lbl_80385B00) - (f32) temp_r6_6, temp_f2_4);
block_190:
    if (!(M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) & 0x100)) {
        goto block_210;
    }
    if (fn_8001C7CC((s32) (&lbl_802995E0 + 0x6E)) != -2) {
        goto block_193;
    }
    M2C_FIELD(arg0, u32 *, 0x34) = 0x12U;
    goto block_210;
block_193:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x10U;
    goto block_210;
case 16:                                            /* switch 1 */
    fn_8018A7C0(0xEU, 0xAU, 0U, 0U, (u32) &sp48, lbl_7_rodata_1B4);
    temp_r3_15 = fn_801EFB1C((f32) M2C_FIELD(arg0, u32 *, 0x318) + lbl_80385B00, (f32) lbl_7_rodata_2C8);
    M2C_FIELD(arg0, u32 *, 0x318) = temp_r3_15;
    temp_r6_7 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), u16 *, 4);
    if (temp_r3_15 < temp_r6_7) {
        goto block_196;
    }
    temp_f2_5 = (f32) M2C_FIELD(arg0, u32 *, 0x318);
    M2C_FIELD(arg0, u32 *, 0x318) = fn_801EFB1C((temp_f2_5 + lbl_80385B00) - (f32) temp_r6_7, temp_f2_5);
block_196:
    M2C_FIELD(arg0, u32 *, 0x5C) = fn_800C5590((u32) arg0, M2C_FIELD(arg0, u32 *, 0x210), 0U, 0xEU, 1U, 2U);
    M2C_FIELD(arg0, u32 *, 0x34) = 0x12U;
    goto block_210;
case 17:                                            /* switch 1 */
    temp_r3_16 = M2C_FIELD(arg0, u32 *, 0x5C);
    if (temp_r3_16 == 0) {
        goto block_199;
    }
    if ((u32) (*temp_r3_16 + 0x10000) != 0xFFFF) {
        goto block_210;
    }
block_199:
    fn_800A0E08(0x28);
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_7_rodata_1BC;
    M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) = 1;
    temp_r7_3 = M2C_FIELD(arg0, u32 **, 0x2CC);
    fn_8_4144(M2C_FIELD(temp_r7_3, u32 *, 0), 0, *(M2C_FIELD(temp_r7_3, s32 *, 0x10) + (M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) * 0x10)) - 1, 0, temp_r7_3);
    fn_8_4174(M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x2CC), u32 *, 0), 0, 0);
    M2C_FIELD(arg0, s32 *, 0xB0) = (s32) (*(M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x2CC), s32 *, 0x10) + (M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) * 0x10)) - 1);
    M2C_FIELD(arg0, s32 *, 0xC8) = 0;
    M2C_FIELD(arg0, u32 *, 0x34) = 0x13U;
    goto block_210;
case 18:                                            /* switch 1 */
    temp_r3_17 = M2C_FIELD(arg0, u32 *, 0x5C);
    if (temp_r3_17 == 0) {
        goto block_202;
    }
    if ((u32) (*temp_r3_17 + 0x10000) != 0xFFFF) {
        goto block_210;
    }
block_202:
    fn_800A0E08(0x28);
    var_r30_5 = 3;
    M2C_FIELD(arg0, f32 *, 0x70) = (f32) lbl_7_rodata_1BC;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) > 5U) {
        goto block_204;
    }
    var_r30_5 = 1;
block_204:
    M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) = var_r30_5;
    temp_r7_4 = M2C_FIELD(arg0, u32 **, 0x2CC);
    fn_8_4144(M2C_FIELD(temp_r7_4, u32 *, 0), 0, *(M2C_FIELD(temp_r7_4, s32 *, 0x10) + (M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) * 0x10)) - 1, 0, temp_r7_4);
    fn_8_4174(M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x2CC), u32 *, 0), 0, 0);
    M2C_FIELD(arg0, s32 *, 0xB0) = (s32) (*(M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x2CC), s32 *, 0x10) + (M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) * 0x10)) - 1);
    M2C_FIELD(arg0, s32 *, 0xC8) = 0;
    if (var_r30_5 != 0) {
        goto block_206;
    }
    M2C_FIELD(arg0, f32 *, 0x74) = (f32) lbl_7_rodata_1BC;
block_206:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x13U;
    goto block_210;
case 19:                                            /* switch 1 */
    if ((s32) M2C_FIELD(arg0, s32 *, 0xC8) != 1) {
        goto block_210;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x70) != lbl_7_rodata_2C4) {
        goto block_210;
    }
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_210:
    temp_r3_18 = M2C_FIELD(arg0, u32 **, 0x2CC);
    if (temp_r3_18 == NULL) {
        goto block_213;
    }
    if ((u32) M2C_FIELD(temp_r3_18, u32 *, 0) == 0U) {
        goto block_213;
    }
    fn_8_4DDC();
    fn_8_4DDC(M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x2CC), u32 *, 0));
block_213:
    return;
}