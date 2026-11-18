#include "types.h"

extern f32 fn_8015F068();
extern void fn_8017B684();
extern const f32 lbl_80388108;
extern const f32 lbl_8038810C;
extern const f32 lbl_80388110;
extern const f32 lbl_80388120;
extern const f32 lbl_80388134;
extern const f32 lbl_80388140;
extern const f32 lbl_80388154;
extern const f32 lbl_80388158;
extern const f32 lbl_8038815C;
extern const f64 lbl_80388118;
extern f32 lbl_80385B00;
extern u8 lbl_8022BAD0[];
extern u8 lbl_802BD1D0[];

s32 fn_80076794(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    u32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 var_f29;
    f32 var_f29_2;
    s16 temp_r0;
    s16 temp_r4;
    s32 temp_r0_2;
    s32 temp_r12;
    s32 temp_r26;
    s32 temp_r3;
    s32 temp_r9_2;
    s32 temp_r9_3;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r10_3;
    s32 var_r11;
    s32 var_r11_2;
    s32 var_r26;
    s32 var_r27;
    s32 var_r28;
    s32 var_r6_2;
    s32 var_r8_2;
    s32 var_r9_2;
    u8 *temp_r24;
    u8 *temp_r9;
    u8 *var_r11_3;
    u8 *var_r25;
    u8 *var_r27_2;
    u8 *var_r29;
    u8 *var_r30;
    u8 *var_r4;
    u8 *var_r5;
    u8 *var_r5_2;
    u8 *var_r6;
    u8 *var_r7;
    u8 *var_r7_2;
    u8 *var_r8;
    u8 *var_r9;

    temp_r24 = lbl_802BD1D0 + 0x260;
    fn_8017B684(M2C_FIELD(temp_r24, u32 *, 0x434), (u32 *) (temp_r24 + 0x438), (u32 *) (temp_r24 + 0x43C), &sp8);
    temp_f31 = lbl_80388154;
    var_r29 = temp_r24;
    var_r28 = 0;
    do {
        var_r27 = 0;
        var_r30 = var_r29;
loop_2:
        var_f29 = lbl_80388108;
        var_r25 = temp_r24 + 0x440;
        var_r26 = 0;
loop_3:
        temp_r4 = M2C_FIELD(var_r25, s16 *, 4);
        temp_f1 = fn_8015F068((s32) ((temp_f31 * M2C_FIELD(temp_r24, f32 *, 0x418) * M2C_FIELD(temp_r24, f32 *, 0x424)) + (f32) (temp_r4 + (((var_r28 * M2C_FIELD(var_r25, s16 *, 2)) + (var_r27 * M2C_FIELD(var_r25, s16 *, 0))) << 0xD))), (s32) temp_r4);
        temp_f0 = M2C_FIELD(var_r25, f32 *, 8);
        var_r26 += 1;
        var_r25 += 0xC;
        var_f29 += temp_f0 * temp_f1;
        if (var_r26 < 5) {
            goto loop_3;
        }
        var_r27 += 1;
        M2C_FIELD(var_r30, f32 *, 0x18) = (f32) (var_f29 * M2C_FIELD(temp_r24, f32 *, 0x428));
        var_r30 += 4;
        if (var_r27 < 8) {
            goto loop_2;
        }
        var_r28 += 1;
        var_r29 += 0x20;
    } while (var_r28 < 8);
    var_r8 = temp_r24;
    var_r9 = temp_r24;
    var_r10 = 0;
    temp_f5 = lbl_8038810C * (lbl_80388120 * M2C_FIELD(temp_r24, f32 *, 8));
    temp_f6 = lbl_8038810C * (lbl_80388120 * M2C_FIELD(temp_r24, f32 *, 0xC));
    do {
        var_r7 = var_r8;
        var_r5 = &temp_r24[((var_r10 - 1) << 5) & 0xE0];
        var_r11 = 0;
        var_r6 = &temp_r24[((var_r10 + 1) << 5) & 0xE0];
        var_ctr = 4;
loop_8:
        temp_f0_2 = M2C_FIELD(&var_r9[((var_r11 + 1) * 4) & 0x1C], f32 *, 0x18) - M2C_FIELD(&var_r9[((var_r11 - 1) * 4) & 0x1C], f32 *, 0x18);
        temp_r0_2 = ((var_r11 * 4) & 0x1C) + 0x18;
        temp_r3 = (((var_r11 + 2) * 4) & 0x1C) + 0x18;
        var_r11 += 2;
        temp_f1_2 = temp_f6 * temp_f0_2;
        temp_f4 = temp_f5 * (M2C_FIELD(var_r6, f32 *, 0x18) - M2C_FIELD(var_r5, f32 *, 0x18));
        temp_f2 = (f32) __frsqrte((temp_f4 * temp_f4) + ((temp_f1_2 * temp_f1_2) + lbl_80388110));
        M2C_FIELD(var_r7, f32 *, 0x118) = (f32) (-temp_f1_2 * temp_f2);
        M2C_FIELD(var_r7, f32 *, 0x11C) = temp_f2;
        M2C_FIELD(var_r7, f32 *, 0x120) = (f32) (-temp_f4 * temp_f2);
        temp_f4_2 = M2C_FIELD(var_r6, f32 *, 0x1C);
        var_r6 += 8;
        temp_f2_2 = M2C_FIELD(var_r5, f32 *, 0x1C);
        var_r5 += 8;
        temp_f1_3 = temp_f6 * (var_r9[temp_r3] - var_r9[temp_r0_2]);
        temp_f4_3 = temp_f5 * (temp_f4_2 - temp_f2_2);
        temp_f2_3 = (f32) __frsqrte((temp_f4_3 * temp_f4_3) + ((temp_f1_3 * temp_f1_3) + lbl_80388110));
        M2C_FIELD(var_r7, f32 *, 0x124) = (f32) (-temp_f1_3 * temp_f2_3);
        M2C_FIELD(var_r7, f32 *, 0x128) = temp_f2_3;
        M2C_FIELD(var_r7, f32 *, 0x12C) = (f32) (-temp_f4_3 * temp_f2_3);
        var_r7 += 0x18;
        var_ctr -= 1;
        if (var_ctr != 0) {
            goto loop_8;
        }
        var_r10 += 1;
        var_r9 += 0x20;
        var_r8 += 0x60;
    } while (var_r10 < 8);
    temp_f2_4 = M2C_FIELD(temp_r24, f32 *, 0x420);
    temp_f0_3 = M2C_FIELD(temp_r24, f32 *, 0x418) + lbl_80385B00;
    M2C_FIELD(temp_r24, f32 *, 0x418) = temp_f0_3;
    if (temp_f0_3 == temp_f2_4) {
        M2C_FIELD(temp_r24, f32 *, 0x418) = (f32) (temp_f0_3 - temp_f2_4);
    }
    temp_f3 = M2C_FIELD(temp_r24, f32 *, 0x420);
    temp_f0_4 = (lbl_80388134 * lbl_80385B00) + M2C_FIELD(temp_r24, f32 *, 0x41C);
    M2C_FIELD(temp_r24, f32 *, 0x41C) = temp_f0_4;
    if (temp_f0_4 == temp_f3) {
        M2C_FIELD(temp_r24, f32 *, 0x41C) = (f32) (temp_f0_4 - temp_f3);
    }
    temp_r9 = lbl_802BD1D0 + 0x260;
    var_r7_2 = lbl_802BD1D0 + 0x6F0;
    var_r10_2 = 0;
    var_r8_2 = 1;
    temp_f6_2 = M2C_FIELD(temp_r9, f32 *, 4);
    temp_f7 = (M2C_FIELD(temp_r9, f32 *, 0x41C) * M2C_FIELD(temp_r9, f32 *, 0x424)) + ((f32) M2C_FIELD(temp_r9, s16 *, 0x444) / lbl_80388154);
    do {
        var_r5_2 = var_r7_2;
        var_r11_2 = 0;
        var_r6_2 = 1;
loop_16:
        var_r27_2 = var_r5_2;
        var_r4 = lbl_8022BAD0;
        var_ctr_2 = 0xA;
loop_17:
        temp_r12 = var_r6_2 + M2C_FIELD(var_r4, s32 *, 0);
        temp_r26 = var_r8_2 + M2C_FIELD(var_r4, s32 *, 4);
        M2C_FIELD(var_r27_2, f32 *, 0) = (f32) ((lbl_80388140 * (f32) temp_r12 * M2C_FIELD(lbl_802BD1D0, f32 *, 0x260)) - (lbl_8038810C * M2C_FIELD(lbl_802BD1D0, f32 *, 0x260)));
        var_f29_2 = (lbl_8038815C * M2C_FIELD(&temp_r9[((temp_r26 & 7) * 0x60) + ((temp_r12 & 7) * 0xC)], f32 *, 0x118)) + lbl_80388158;
        M2C_FIELD(var_r27_2, f32 *, 4) = (f32) (M2C_FIELD(&temp_r9[((temp_r26 << 5) & 0xE0) + ((temp_r12 * 4) & 0x1C)], f32 *, 0x18) + M2C_FIELD(temp_r9, f32 *, 0x14));
        M2C_FIELD(var_r27_2, f32 *, 8) = (f32) ((lbl_80388140 * (f32) temp_r26 * temp_f6_2) - (lbl_8038810C * temp_f6_2));
        if (var_f29_2 < lbl_8038810C) {
            var_f29_2 = lbl_8038810C;
        }
        if (var_f29_2 > lbl_80388110) {
            var_f29_2 = lbl_80388110;
        }
        var_r4 += 8;
        M2C_FIELD(var_r27_2, f32 *, 0x10) = var_f29_2;
        M2C_FIELD(var_r27_2, f32 *, 0x14) = var_f29_2;
        M2C_FIELD(var_r27_2, f32 *, 0x18) = var_f29_2;
        M2C_FIELD(var_r27_2, f32 *, 0x20) = (f32) ((f32) M2C_FIELD(temp_r9, s32 *, 0x438) * (((f32) temp_r12 * lbl_80388140) + (temp_f7 * (f32) M2C_FIELD(temp_r9, s16 *, 0x440))));
        M2C_FIELD(var_r27_2, f32 *, 0x24) = (f32) ((f32) M2C_FIELD(temp_r9, s32 *, 0x43C) * (((f32) temp_r26 * lbl_80388140) + (temp_f7 * (f32) M2C_FIELD(temp_r9, s16 *, 0x442))));
        var_r27_2 += 0x30;
        var_ctr_2 -= 1;
        if (var_ctr_2 != 0) {
            goto loop_17;
        }
        var_r11_2 += 1;
        var_r6_2 += 2;
        var_r5_2 += 0x1E0;
        if (var_r11_2 < 4) {
            goto loop_16;
        }
        var_r10_2 += 1;
        var_r8_2 += 2;
        var_r7_2 += 0x780;
    } while (var_r10_2 < 4);
    var_r11_3 = lbl_802BD1D0 + 0x24F0;
    var_r10_3 = 0;
    temp_f1_4 = M2C_FIELD(temp_r9, f32 *, 4);
    temp_r0 = M2C_FIELD(temp_r9, s16 *, 0x442);
    do {
        var_r9_2 = 0;
        var_ctr_3 = 2;
loop_26:
        temp_r9_2 = var_r9_2;
        temp_r9_3 = var_r9_2;
        var_r9_2 += 1;
        M2C_FIELD(var_r11_3, f32 *, 0) = (f32) (((f32) temp_r9_2 * M2C_FIELD(lbl_802BD1D0, f32 *, 0x260)) - (lbl_8038810C * M2C_FIELD(lbl_802BD1D0, f32 *, 0x260)));
        M2C_FIELD(var_r11_3, f32 *, 4) = (f32) (M2C_FIELD(temp_r9, f32 *, 0x14) - M2C_FIELD(temp_r9, f32 *, 0x428));
        M2C_FIELD(var_r11_3, f32 *, 8) = (f32) (((f32) var_r10_3 * temp_f1_4) - (lbl_8038810C * temp_f1_4));
        M2C_FIELD(var_r11_3, f32 *, 0x1C) = (f32) lbl_80388110;
        M2C_FIELD(var_r11_3, f32 *, 0x10) = (f32) lbl_80388110;
        M2C_FIELD(var_r11_3, f32 *, 0x14) = (f32) lbl_80388110;
        M2C_FIELD(var_r11_3, f32 *, 0x18) = (f32) lbl_80388110;
        M2C_FIELD(var_r11_3, f32 *, 0x20) = (f32) ((f32) M2C_FIELD(temp_r9, s32 *, 0x438) * ((temp_f7 * (f32) M2C_FIELD(temp_r9, s16 *, 0x440)) + (f32) temp_r9_3));
        M2C_FIELD(var_r11_3, f32 *, 0x24) = (f32) ((f32) M2C_FIELD(temp_r9, s32 *, 0x43C) * ((temp_f7 * (f32) temp_r0) + (f32) var_r10_3));
        var_r11_3 += 0x30;
        var_ctr_3 -= 1;
        if (var_ctr_3 != 0) {
            goto loop_26;
        }
        var_r10_3 += 1;
    } while (var_r10_3 < 2);
    return temp_r0 ^ 0x80000000;
}