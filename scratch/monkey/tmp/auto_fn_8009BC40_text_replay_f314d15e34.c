#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802346F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern s16 lbl_802BD0A0;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern M2C_UNK lbl_80385DF4;
extern M2C_UNK lbl_80385DFC;
extern f32 lbl_80385E04;
extern M2C_UNK lbl_80385E0C;
extern void *lbl_80385FAC;
extern const f32 lbl_803888B8;
extern const f32 lbl_803888BC;
extern const f32 lbl_803888C4;
extern const f32 lbl_803888E4;
extern f32 lbl_8038890C;
extern const f32 lbl_80388928;
extern const f32 lbl_8038892C;
extern f32 lbl_80388930;
extern f32 lbl_80388934;
extern const f32 lbl_80388938;
extern f32 lbl_8038893C;
extern const f32 lbl_80388940;
extern const f32 lbl_80388944;
extern const f32 lbl_80388948;
extern const f32 lbl_8038894C;
extern f32 lbl_80388950;

void fn_8009BC40(u32 arg0) {
    M2C_UNK sp4C;
    M2C_UNK sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    M2C_UNK sp8;
    M2C_UNK *var_r4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f30_4;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f29;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r7_2;
    s16 var_r4_2;
    s32 temp_r27;
    s32 temp_r4;
    s32 var_r27_2;
    s32 var_r28_4;
    s32 var_r29;
    s32 var_r31;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r25;
    u32 var_r27;
    u32 var_r27_3;
    u32 var_r28;
    u32 var_r28_2;
    u32 var_r28_3;
    u32 var_r29_2;
    u32 var_r29_3;
    u8 temp_ret;
    void *temp_r6;
    void *temp_r7;
    void *var_r5;

    var_r4 = &lbl_802346F0;
    M2C_FIELD(arg0, u8 *, 0x148) = (u8) M2C_FIELD(arg0, u8 *, 0x149);
    M2C_FIELD(arg0, u8 *, 0x149) = 0U;
    temp_r3 = M2C_FIELD(arg0, s16 *, 0x14E);
    f32 __m2c_bw1;
    __typeof__(fn_800969D0((u32) M2C_FIELD(var_r5, s16 *, 4), (u32) ((u8 *)&lbl_802346F0 + 0x90 + (M2C_FIELD(var_r5, s16 *, 6) * 0x10)), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */), var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_8010C3C4(0U, (u32) var_r4_2, (u32) var_r5)) __m2c_bw3;
    __typeof__(fn_8009145C((u32) M2C_FIELD(var_r5, s16 *, 4), (u32) ((u8 *)&lbl_802346F0 + 0x90 + (M2C_FIELD(var_r5, s16 *, 6) * 0x10)), 0U, arg0, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_803888BC, lbl_803888B8)) __m2c_bw4;
    __typeof__(fn_8001CEAC()) __m2c_bw5;
    if (temp_r3 != 0) {
        var_r4 = (M2C_UNK *) (u32) (u64) fn_8009C678((u32) temp_r3);
        M2C_FIELD(arg0, s16 *, 0x14E) = 0;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x14C) <= 0) {
        M2C_FIELD(arg0, s16 *, 0xCA) = 0;
    }
    temp_f30 = lbl_803888C4;
    var_r27 = arg0;
    var_r28 = arg0;
    var_r29 = 0;
    do {
        if ((s16) M2C_FIELD(var_r27, s16 *, 0xC8) == 0) {
            var_r4 = (M2C_UNK *) (u32) (u64) fn_80067A14((u32) M2C_FIELD(var_r27, s16 *, 0xCC), (u32) var_r4, M2C_ERROR(/* Read from unset register $r5 */));
        }
        temp_r0 = M2C_FIELD(var_r27, s16 *, 0xC8);
        var_r29 += 1;
        temp_f1 = M2C_FIELD(var_r28, f32 *, 0xC0);
        var_r27 += 2;
        M2C_FIELD(var_r28, f32 *, 0xC0) = (f32) ((lbl_80385B00 * (temp_f30 * ((f32) temp_r0 - temp_f1))) + temp_f1);
        var_r28 += 4;
    } while (var_r29 < 2);
    if ((s16) M2C_FIELD(arg0, s16 *, 0x138) != 0) {
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x134);
        M2C_FIELD(arg0, f32 *, 0x134) = (f32) ((lbl_803888E4 * (lbl_803888BC - temp_f2) * lbl_80385B00) + temp_f2);
        fn_800679D4((u32) M2C_FIELD(arg0, s16 *, 0x13E), (u32) (u64) fn_800679D4((u32) M2C_FIELD(arg0, s16 *, 0x13C), (u32) var_r4, M2C_ERROR(/* Read from unset register $r5 */)), M2C_ERROR(/* Read from unset register $r5 */));
    } else {
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x134);
        M2C_FIELD(arg0, f32 *, 0x134) = (f32) ((lbl_803888E4 * -temp_f2_2 * lbl_80385B00) + temp_f2_2);
        fn_80067A14((u32) M2C_FIELD(arg0, s16 *, 0x13E), (u32) (u64) fn_80067A14((u32) M2C_FIELD(arg0, s16 *, 0x13C), (u32) var_r4, M2C_ERROR(/* Read from unset register $r5 */)), M2C_ERROR(/* Read from unset register $r5 */));
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x142) != 0) {
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) ((lbl_80388928 * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x144));
        if (M2C_FIELD(arg0, f32 *, 0x144) > lbl_803888BC) {
            M2C_FIELD(arg0, f32 *, 0x144) = (f32) lbl_803888BC;
        }
    }
    lbl_80385E04 = M2C_FIELD(arg0, f32 *, 0x134);
    M2C_FIELD(&lbl_80385DFC, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0xC0);
    M2C_FIELD(&lbl_80385DFC, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0xC4);
    if ((s16) M2C_FIELD(arg0, s16 *, 0xD0) != 0) {
        if (lbl_802BD0A0 & 0x800) {
            var_f29 = lbl_803888BC;
        } else {
            var_f29 = lbl_803888B8;
        }
        temp_ret = fn_8001CDA4();
        var_f1 = (*( f32 *)(void *)&(temp_ret));
        if (temp_ret != 0) {
            M2C_FIELD(&lbl_80385DF4, f32 *, 0) = var_f29;
            M2C_FIELD(&lbl_80385DF4, f32 *, 4) = var_f29;
        } else {
            temp_f2_3 = (lbl_80385B00 * (lbl_803888C4 * (var_f29 - M2C_FIELD(&lbl_80385DF4, f32 *, 0)))) + M2C_FIELD(&lbl_80385DF4, f32 *, 0);
            M2C_FIELD(&lbl_80385DF4, f32 *, 0) = temp_f2_3;
            var_f1 = lbl_803888C4 * (var_f29 - temp_f2_3);
            M2C_FIELD(&lbl_80385DF4, f32 *, 4) = (f32) ((lbl_80385B00 * var_f1) + M2C_FIELD(&lbl_80385DF4, f32 *, 4));
        }
    } else {
        temp_f2_4 = (lbl_803888C4 * -M2C_FIELD(&lbl_80385DF4, f32 *, 0) * lbl_80385B00) + M2C_FIELD(&lbl_80385DF4, f32 *, 0);
        M2C_FIELD(&lbl_80385DF4, f32 *, 0) = temp_f2_4;
        var_f1 = lbl_803888C4 * (lbl_803888BC - temp_f2_4);
        M2C_FIELD(&lbl_80385DF4, f32 *, 4) = (f32) ((var_f1 * lbl_80385B00) + M2C_FIELD(&lbl_80385DF4, f32 *, 4));
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x150) != 0) {
loop_47:
        var_r4_2 = M2C_FIELD(arg0, s16 *, 0x152);
        if ((s32) ((s32) M2C_FIELD(arg0, s32 *, 0x15C) >> 8) >= (s16) *((u8 *)&lbl_802346F0 + 0x1EC + (var_r4_2 * 8))) {
            var_r5 = (u8 *)&lbl_802346F0 + 0x1EC + (var_r4_2 * 8);
            temp_r0_2 = M2C_FIELD(var_r5, s16 *, 2);
            if ((u32) temp_r0_2 <= 0xCU) {
                switch (temp_r0_2) {
                case 0:
                    *((u8 *)&lbl_80385E0C + M2C_FIELD(var_r5, s16 *, 4)) = (s8) M2C_FIELD(var_r5, s16 *, 6);
                    break;
                case 1:
                    *(arg0 + ((M2C_FIELD(var_r5, s16 *, 4) * 2) + 0x154)) = M2C_FIELD(var_r5, s16 *, 6);
                    break;
                case 3:
                    temp_r7 = (u8 *)&lbl_802346F0 + 0x90 + (M2C_FIELD(var_r5, s16 *, 6) * 0x10);
                    __m2c_bw1 = (fn_800D335C((u32) &sp8, 0U, 0U, (u32) M2C_FIELD(var_r5, s16 *, 4), (u32) temp_r7, 0U, 0U, 1U, M2C_FIELD(temp_r7, f32 *, 0xC)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
                    break;
                case 4:
                    __m2c_bw2 = (fn_800969D0((u32) M2C_FIELD(var_r5, s16 *, 4), (u32) ((u8 *)&lbl_802346F0 + 0x90 + (M2C_FIELD(var_r5, s16 *, 6) * 0x10)), (u32) var_r5, M2C_ERROR(/* Read from unset register $r6 */), var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
                    break;
                case 5:
                    var_r28_2 = arg0;
                    temp_f29 = lbl_8038892C;
                    var_r29_2 = arg0;
                    var_r31 = 0;
                    do {
                        temp_f30_2 = lbl_80385B00 * (f32) ((fn_80015AFC(2) >> 3) + 0x80);
                        M2C_FIELD(var_r28_2, s16 *, 0x1BA) = (s16) (temp_f30_2 * fn_8015EFD0((s32) M2C_FIELD(var_r28_2, s16 *, 0x1AA)));
                        M2C_FIELD(var_r28_2, s16 *, 0x1BE) = (s16) (temp_f30_2 * -fn_8015F068((s32) M2C_FIELD(var_r28_2, s16 *, 0x1AA)));
                        M2C_FIELD(var_r28_2, s16 *, 0x1BC) = (s16) (lbl_80385B00 * (f32) (fn_80015AFC(2) - 0x80));
                        M2C_FIELD(var_r29_2, f32 *, 0x184) = (f32) (lbl_80385B00 * (temp_f29 * fn_8015F068((s32) M2C_FIELD(var_r28_2, s16 *, 0x1AA))));
                        var_f1 = temp_f29 * fn_8015EFD0((s32) M2C_FIELD(var_r28_2, s16 *, 0x1AA));
                        var_r31 += 1;
                        var_r28_2 += 6;
                        M2C_FIELD(var_r29_2, f32 *, 0x18C) = (f32) (lbl_80385B00 * var_f1);
                        var_r29_2 += 0xC;
                    } while (var_r31 < 3);
                    break;
                case 6:
                    var_r29_3 = arg0;
                    temp_f29_2 = lbl_80388930;
                    var_r28_3 = arg0;
                    temp_f30_3 = lbl_80388934;
                    var_r27_2 = 0;
                    do {
                        M2C_FIELD(var_r29_3, s16 *, 0x1BA) = (s16) ((lbl_80385B00 * (f32) ((fn_80015AFC(2) - 0x80) * 0x10)) + (f32) M2C_FIELD(var_r29_3, s16 *, 0x1BA));
                        M2C_FIELD(var_r29_3, s16 *, 0x1BC) = (s16) ((lbl_80385B00 * (f32) ((fn_80015AFC(2) - 0x80) * 8)) + (f32) M2C_FIELD(var_r29_3, s16 *, 0x1BC));
                        var_r27_2 += 1;
                        M2C_FIELD(var_r29_3, s16 *, 0x1BE) = (s16) ((lbl_80385B00 * (f32) ((fn_80015AFC(2) - 0x80) * 0x10)) + (f32) M2C_FIELD(var_r29_3, s16 *, 0x1BE));
                        var_r29_3 += 6;
                        M2C_FIELD(var_r28_3, f32 *, 0x184) = (f32) ((temp_f29_2 * M2C_FIELD(var_r28_3, f32 *, 0x160) * lbl_80385B00) + M2C_FIELD(var_r28_3, f32 *, 0x184));
                        M2C_FIELD(var_r28_3, f32 *, 0x188) = (f32) ((temp_f30_3 * lbl_80385B00) + M2C_FIELD(var_r28_3, f32 *, 0x188));
                        var_f1 = lbl_80385B00;
                        M2C_FIELD(var_r28_3, f32 *, 0x18C) = (f32) ((temp_f29_2 * M2C_FIELD(var_r28_3, f32 *, 0x160) * var_f1) + M2C_FIELD(var_r28_3, f32 *, 0x18C));
                        var_r28_3 += 0xC;
                        M2C_FIELD(arg0, s16 *, 0x1CC) = 0x5A00;
                    } while (var_r27_2 < 3);
                    break;
                case 7:
                    if ((void *) lbl_80385FAC != NULL) {
                        temp_r7_2 = M2C_FIELD(var_r5, s16 *, 4);
                        var_r4_2 = temp_r7_2 * 6;
                        temp_f2_5 = (f32) (M2C_FIELD(var_r5, s16 *, 6) * 0x3C);
                        temp_r6 = (u8 *)&lbl_802346F0 + 0x1CC + var_r4_2;
                        var_r5 = (u8 *)&lbl_802346F0 + 0x190 + (temp_r7_2 * 0xC);
                        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                        if (temp_f2_5 == lbl_803888B8) {
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x198) = (f32) M2C_FIELD(var_r5, f32 *, 0);
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x19C) = (f32) M2C_FIELD(var_r5, f32 *, 4);
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x1A0) = (f32) M2C_FIELD(var_r5, f32 *, 8);
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x18C) = (f32) M2C_FIELD(var_r5, f32 *, 0);
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x190) = (f32) M2C_FIELD(var_r5, f32 *, 4);
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x194) = (f32) M2C_FIELD(var_r5, f32 *, 8);
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x180) = (f32) M2C_FIELD(var_r5, f32 *, 0);
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x184) = (f32) M2C_FIELD(var_r5, f32 *, 4);
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x188) = (f32) M2C_FIELD(var_r5, f32 *, 8);
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1BC) = (s16) M2C_FIELD(temp_r6, s16 *, 0);
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1BE) = (s16) M2C_FIELD(temp_r6, s16 *, 2);
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1C0) = (s16) M2C_FIELD(temp_r6, s16 *, 4);
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1B6) = (s16) M2C_FIELD(temp_r6, s16 *, 0);
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1B8) = (s16) M2C_FIELD(temp_r6, s16 *, 2);
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1BA) = (s16) M2C_FIELD(temp_r6, s16 *, 4);
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1B0) = (s16) M2C_FIELD(temp_r6, s16 *, 0);
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1B2) = (s16) M2C_FIELD(temp_r6, s16 *, 2);
                            var_r4_2 = M2C_FIELD(temp_r6, s16 *, 4);
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1B4) = var_r4_2;
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x1A4) = (f32) lbl_803888B8;
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x1A8) = (f32) lbl_803888B8;
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x1AC) = (f32) lbl_803888B8;
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1C2) = 0;
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1C4) = 0;
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1C6) = 0;
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x17C) = (f32) lbl_803888B8;
                        } else {
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x180) = (f32) M2C_FIELD(var_r5, f32 *, 0);
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x184) = (f32) M2C_FIELD(var_r5, f32 *, 4);
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x188) = (f32) M2C_FIELD(var_r5, f32 *, 8);
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1B0) = (s16) M2C_FIELD(temp_r6, s16 *, 0);
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1B2) = (s16) M2C_FIELD(temp_r6, s16 *, 2);
                            M2C_FIELD(lbl_80385FAC, s16 *, 0x1B4) = (s16) M2C_FIELD(temp_r6, s16 *, 4);
                            M2C_FIELD(lbl_80385FAC, f32 *, 0x17C) = temp_f2_5;
                        }
                    }
                    __m2c_bw3 = (fn_8010C3C4(0U, (u32) var_r4_2, (u32) var_r5));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
                    break;
                case 8:
                    M2C_FIELD(arg0, s16 *, 0x142) = 1;
                    break;
                case 9:
                    __m2c_bw4 = (fn_8009145C((u32) M2C_FIELD(var_r5, s16 *, 4), (u32) ((u8 *)&lbl_802346F0 + 0x90 + (M2C_FIELD(var_r5, s16 *, 6) * 0x10)), 0U, arg0, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_803888BC, lbl_803888B8));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw4);
                    break;
                case 10:
                    temp_ret_2 = fn_8009145C(0x8CU, (u32) ((u8 *)&lbl_802346F0 + 0x90 + (M2C_FIELD(var_r5, s16 *, 6) * 0x10)), 0U, arg0, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_803888BC, lbl_803888B8);
                    var_f1 = (*( f32 *)(void *)&(temp_ret_2));
                    M2C_FIELD(arg0, s16 *, 0x140) = temp_ret_2;
                    break;
                case 11:
                    temp_ret_3 = fn_80091020((u32) M2C_FIELD(arg0, s16 *, 0x140), lbl_803888B8);
                    var_f1 = (*( f32 *)(void *)&(temp_ret_3));
                    M2C_FIELD(arg0, s16 *, 0x140) = temp_ret_3;
                    break;
                case 12:
                    __m2c_bw5 = (fn_8001CEAC());
                    var_f1 = (*( f32 *)(void *)&__m2c_bw5);
                    break;
                }
            }
            M2C_FIELD(arg0, s16 *, 0x152) = (s16) (M2C_FIELD(arg0, s16 *, 0x152) + 1);
            goto loop_47;
        }
        if ((s8) M2C_FIELD(&lbl_80385E0C, u8 *, 3) == 0) {
            if (fn_80015AFC(0) < 0x40) {
                sp1C = lbl_803888B8;
                temp_f4 = (f32) fn_80015AFC(2);
                sp24 = lbl_803888B8;
                sp20 = (lbl_8038893C * temp_f4 * lbl_80388940) + lbl_80388938;
                temp_f29_3 = (lbl_8038893C * (f32) fn_80015AFC(2) * lbl_80388940) + lbl_80388938;
                temp_r27 = fn_80015AFC(2) << 8;
                temp_f1_2 = temp_f29_3 * fn_8015F068(temp_r27);
                sp14 = lbl_8038890C;
                sp10 = temp_f1_2;
                sp18 = temp_f29_3 * fn_8015EFD0(temp_r27);
                temp_f3 = (f32) fn_80015AFC(0);
                fn_8009AA74(arg0, lbl_80388944, (temp_f3 * lbl_80388940) + lbl_803888BC, temp_f3, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            }
        }
        temp_f2_6 = lbl_80385B00 * lbl_80385B00;
        if ((s8) M2C_FIELD(&lbl_80385E0C, u8 *, 3) != 0) {
            var_r25 = arg0;
            var_r27_3 = arg0;
            temp_f31 = lbl_80388948 * temp_f2_6;
            var_r28_4 = 0;
            temp_f30_4 = lbl_8038894C * temp_f2_6;
            do {
                if ((s16) M2C_FIELD(arg0, s16 *, 0x1CC) < 0) {
                    M2C_FIELD(var_r25, f32 *, 0x188) = (f32) (M2C_FIELD(var_r25, f32 *, 0x188) + temp_f31);
                    temp_f0 = M2C_FIELD(var_r25, f32 *, 0x184);
                    M2C_FIELD(var_r25, f32 *, 0x184) = (f32) ((temp_f0 * lbl_80388950) + temp_f0);
                    temp_f0_2 = M2C_FIELD(var_r25, f32 *, 0x188);
                    M2C_FIELD(var_r25, f32 *, 0x188) = (f32) ((temp_f0_2 * lbl_80388950) + temp_f0_2);
                    temp_f0_3 = M2C_FIELD(var_r25, f32 *, 0x18C);
                    M2C_FIELD(var_r25, f32 *, 0x18C) = (f32) ((temp_f0_3 * lbl_80388950) + temp_f0_3);
                } else {
                    M2C_FIELD(var_r25, f32 *, 0x188) = (f32) (M2C_FIELD(var_r25, f32 *, 0x188) + temp_f30_4);
                }
                M2C_FIELD(var_r25, f32 *, 0x160) = (f32) (M2C_FIELD(var_r25, f32 *, 0x160) + M2C_FIELD(var_r25, f32 *, 0x184));
                M2C_FIELD(var_r25, f32 *, 0x164) = (f32) (M2C_FIELD(var_r25, f32 *, 0x164) + M2C_FIELD(var_r25, f32 *, 0x188));
                M2C_FIELD(var_r25, f32 *, 0x168) = (f32) (M2C_FIELD(var_r25, f32 *, 0x168) + M2C_FIELD(var_r25, f32 *, 0x18C));
                fn_8001295C((s32) &sp4C, var_r27_3 + 0x1A8, 4);
                fn_8001295C((s32) &sp28, var_r27_3 + 0x1BA, 4);
                fn_80013228(&sp4C, &sp4C, &sp28);
                fn_80011D4C((s32) &sp4C, var_r27_3 + 0x1A8, 4);
                var_r28_4 += 1;
                var_r27_3 += 6;
                var_r25 += 0xC;
            } while (var_r28_4 < 3);
        }
        temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x1CC);
        if (temp_r3_2 > 0) {
            M2C_FIELD(arg0, s16 *, 0x1CC) = (s16) (temp_r3_2 - lbl_80385AFC);
            if ((s16) M2C_FIELD(arg0, s16 *, 0x1CC) <= 0) {
                M2C_FIELD(arg0, s16 *, 0x1CC) = 0;
            }
        }
        temp_r4 = M2C_FIELD(arg0, s32 *, 0x15C);
        if (temp_r4 < 0xE1000) {
            M2C_FIELD(arg0, s32 *, 0x15C) = (s32) (temp_r4 + lbl_80385AFC);
        }
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xB) {
        fn_801047C0((s32) M2C_FIELD(arg0, s16 *, 0x14C));
    }
}