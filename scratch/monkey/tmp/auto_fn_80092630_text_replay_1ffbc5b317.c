#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802C9640;
extern const f32 lbl_8038864C;
extern const f32 lbl_80388658;

u32 fn_80092630(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    s16 sp2C;
    s16 sp2A;
    s16 sp28;
    f32 sp24;
    f64 sp1C;
    s16 sp18;
    s16 sp16;
    s16 sp14;
    f32 sp10;
    f64 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f1;
    s16 temp_r0;
    s16 temp_r10;
    s16 temp_r10_2;
    s16 temp_r11;
    s16 temp_r11_2;
    s16 temp_r11_3;
    s16 temp_r12;
    s16 temp_r17;
    s16 temp_r6;
    s16 temp_r7_3;
    s16 temp_r7_4;
    s16 temp_r8;
    s16 temp_r9;
    s16 temp_r9_2;
    s16 temp_r9_3;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_r16;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r0_2;
    u32 var_ctr;
    u32 var_ctr_4;
    u32 var_ctr_5;
    u32 var_r3;
    u32 var_r4;
    u8 temp_r7;
    u8 *temp_r20;
    u8 *temp_r7_2;
    void *var_r12;
    void *var_r12_2;
    void *var_r12_3;
    void *var_r12_4;
    u8 *var_r18;
    u8 *var_r19;
    u8 *var_r24;
    u8 *var_r25;

    u8 *unkspC;
    u8 *unksp20;
    var_r3 = arg0;
    var_f1 = farg0;
    temp_r20 = (unsigned char *) (*((u8 *)&lbl_802C9640 + (arg1 * 4)));
    if ((temp_r20 == NULL) || (temp_r7 = M2C_FIELD(temp_r20, u8 *, 0), (((s8) temp_r7 > 0) == 0))) {
        var_r6 = 0;
        if ((s32) arg2 > 0) {
            temp_r4 = arg2 - 8;
            if ((s32) arg2 > 8) {
                var_ctr = (u32) (temp_r4 + 7) >> 3U;
                if (temp_r4 > 0) {
                    do {
                        M2C_FIELD(var_r3, f32 *, 0) = (f32) lbl_80388658;
                        var_r6 += 8;
                        M2C_FIELD(var_r3, f32 *, 4) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 8) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, s16 *, 0xC) = 0;
                        M2C_FIELD(var_r3, s16 *, 0xE) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x10) = 0;
                        M2C_FIELD(var_r3, f32 *, 0x14) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 0x18) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 0x1C) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, s16 *, 0x20) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x22) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x24) = 0;
                        M2C_FIELD(var_r3, f32 *, 0x28) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 0x2C) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 0x30) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, s16 *, 0x34) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x36) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x38) = 0;
                        M2C_FIELD(var_r3, f32 *, 0x3C) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 0x40) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 0x44) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, s16 *, 0x48) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x4A) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x4C) = 0;
                        M2C_FIELD(var_r3, f32 *, 0x50) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 0x54) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 0x58) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, s16 *, 0x5C) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x5E) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x60) = 0;
                        M2C_FIELD(var_r3, f32 *, 0x64) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 0x68) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 0x6C) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, s16 *, 0x70) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x72) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x74) = 0;
                        M2C_FIELD(var_r3, f32 *, 0x78) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 0x7C) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 0x80) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, s16 *, 0x84) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x86) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x88) = 0;
                        M2C_FIELD(var_r3, f32 *, 0x8C) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 0x90) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, f32 *, 0x94) = (f32) lbl_80388658;
                        M2C_FIELD(var_r3, s16 *, 0x98) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x9A) = 0;
                        M2C_FIELD(var_r3, s16 *, 0x9C) = 0;
                        var_r3 += 0xA0;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
            }
            var_ctr_2 = arg2 - var_r6;
            if (var_r6 < (s32) arg2) {
                do {
                    M2C_FIELD(var_r3, f32 *, 0) = (f32) lbl_80388658;
                    M2C_FIELD(var_r3, f32 *, 4) = (f32) lbl_80388658;
                    M2C_FIELD(var_r3, f32 *, 8) = (f32) lbl_80388658;
                    M2C_FIELD(var_r3, s16 *, 0xC) = 0;
                    M2C_FIELD(var_r3, s16 *, 0xE) = 0;
                    M2C_FIELD(var_r3, s16 *, 0x10) = 0;
                    var_r3 += 0x14;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
        return 0U;
    }
    if (var_f1 < lbl_80388658) {
        var_f1 = lbl_80388658;
    }
    temp_r6 = M2C_FIELD(temp_r20, s16 *, 4);
    ((s32)0);
    if (var_f1 == (f32) temp_r6) {
        var_f1 = (f32) (temp_r6 - 1);
    }
    temp_f1 = var_f1 * __fres((f32) (s8) temp_r7);
    temp_r4_2 = (s32) temp_f1;
    var_r6_2 = temp_r4_2 + 1;
    if ((s32) (var_r6_2 * (s8) M2C_FIELD(temp_r20, u8 *, 0)) >= (s16) M2C_FIELD(temp_r20, s16 *, 4)) {
        var_r6_2 -= 1;
    }
    temp_r7_2 = temp_r20 + M2C_FIELD(temp_r20, s32 *, 0xC);
    var_r19 = temp_r7_2;
    temp_f2 = temp_f1 - (f32) temp_r4_2;
    temp_f3 = lbl_8038864C - temp_f2;
    if (temp_r4_2 > 0) {
        var_r19 = temp_r7_2 + (((s8) M2C_FIELD(temp_r20, u8 *, 2) + ((s8) M2C_FIELD(temp_r20, u8 *, 3) * (temp_r4_2 - 1))) * 6);
    }
    var_r18 = temp_r7_2;
    if (var_r6_2 > 0) {
        var_r18 = temp_r7_2 + (((s8) M2C_FIELD(temp_r20, u8 *, 2) + ((s8) M2C_FIELD(temp_r20, u8 *, 3) * (var_r6_2 - 1))) * 6);
    }
    ((s32)0);
    var_r16 = (s8) M2C_FIELD(temp_r20, u8 *, 2) >> 1;
    if (var_r16 > (s32) arg2) {
        var_r16 = (s32) arg2;
    }
    var_r25 = temp_r20 + 0x10;
    var_r24 = temp_r7_2;
    var_ctr_3 = var_r16;
    if (var_r16 > 0) {
        do {
            temp_r7_3 = M2C_FIELD(var_r25, s16 *, 0);
            if ((temp_r7_3 >= 0) && (temp_r4_2 > 0)) {
                var_r12 = var_r19 + (temp_r7_3 * 6);
            } else {
                var_r12 = var_r24;
            }
            sp8 = M2C_FIELD(var_r12, f64 *, 0);
            sp10 = (f32) M2C_FIELD(var_r12, f64 *, 4);
            if ((temp_r7_3 >= 0) && (var_r6_2 > 0)) {
                var_r12_2 = var_r18 + (temp_r7_3 * 6);
            } else {
                var_r12_2 = var_r24;
            }
            temp_r9 = M2C_FIELD(var_r25, s16 *, 2);
            sp1C = M2C_FIELD(var_r12_2, f64 *, 0);
            sp24 = (f32) M2C_FIELD(var_r12_2, f64 *, 4);
            if ((temp_r9 >= 0) && (temp_r4_2 > 0)) {
                var_r12_3 = var_r19 + (temp_r9 * 6);
            } else {
                var_r12_3 = var_r24 + 6;
            }
            sp14 = M2C_FIELD(var_r12_3, s16 *, 0);
            sp16 = M2C_FIELD(var_r12_3, s16 *, 2);
            sp18 = M2C_FIELD(var_r12_3, s16 *, 4);
            if ((temp_r9 >= 0) && (var_r6_2 > 0)) {
                var_r12_4 = var_r18 + (temp_r9 * 6);
            } else {
                var_r12_4 = var_r24 + 6;
            }
            temp_r0 = M2C_FIELD(var_r12_4, s16 *, 2);
            temp_r8 = M2C_FIELD(var_r12_4, s16 *, 4);
            temp_r10 = 0x8000 - sp16;
            temp_r7_4 = M2C_FIELD(var_r12_4, s16 *, 0);
            temp_r9_2 = sp18 + 0x8000;
            temp_r11 = sp14 + 0x8000;
            temp_r12 = temp_r0 - sp16;
            temp_r11_2 = temp_r8 - sp18;
            temp_r10_2 = temp_r0 - temp_r10;
            temp_r9_3 = temp_r8 - temp_r9_2;
            temp_r17 = temp_r7_4 - sp14;
            temp_r11_3 = temp_r7_4 - temp_r11;
            sp28 = temp_r7_4;
            M2C_FIELD(var_r3, f32 *, 0) = (f32) (((f32) sp8 * temp_f3) + ((f32) sp1C * temp_f2));
            M2C_FIELD(var_r3, f32 *, 4) = (f32) (((u32) unkspC * temp_f3) + ((u32) unksp20 * temp_f2));
            sp2A = temp_r0;
            sp2C = temp_r8;
            M2C_FIELD(var_r3, f32 *, 8) = (f32) ((sp10 * temp_f3) + (sp24 * temp_f2));
            if ((u32) ((temp_r17 * temp_r17) + ((temp_r12 * temp_r12) + (temp_r11_2 * temp_r11_2))) < (u32) ((temp_r11_3 * temp_r11_3) + ((temp_r10_2 * temp_r10_2) + (temp_r9_3 * temp_r9_3)))) {
                M2C_FIELD(var_r3, s16 *, 0xC) = (s16) (((f32) temp_r17 * temp_f2) + (f32) sp14);
                M2C_FIELD(var_r3, s16 *, 0xE) = (s16) (((f32) temp_r12 * temp_f2) + (f32) sp16);
                M2C_FIELD(var_r3, s16 *, 0x10) = (s16) (((f32) temp_r11_2 * temp_f2) + (f32) sp18);
            } else {
                M2C_FIELD(var_r3, s16 *, 0xC) = (s16) (((f32) temp_r11_3 * temp_f2) + (f32) temp_r11);
                M2C_FIELD(var_r3, s16 *, 0xE) = (s16) (((f32) temp_r10_2 * temp_f2) + (f32) temp_r10);
                M2C_FIELD(var_r3, s16 *, 0x10) = (s16) (((f32) temp_r9_3 * temp_f2) + (f32) temp_r9_2);
            }
            var_r3 += 0x14;
            var_r25 += 4;
            var_r24 += 0xC;
            var_ctr_3 -= 1;
        } while (var_ctr_3 != 0);
    }
    var_r4 = arg2 - var_r16;
    if (var_r16 < (s32) arg2) {
        temp_r0_2 = var_r4 >> 3U;
        var_ctr_4 = temp_r0_2;
        if (temp_r0_2 != 0) {
            do {
                M2C_FIELD(var_r3, f32 *, 0) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 4) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 8) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, s16 *, 0xC) = 0;
                M2C_FIELD(var_r3, s16 *, 0xE) = 0;
                M2C_FIELD(var_r3, s16 *, 0x10) = 0;
                M2C_FIELD(var_r3, f32 *, 0x14) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 0x18) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 0x1C) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, s16 *, 0x20) = 0;
                M2C_FIELD(var_r3, s16 *, 0x22) = 0;
                M2C_FIELD(var_r3, s16 *, 0x24) = 0;
                M2C_FIELD(var_r3, f32 *, 0x28) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 0x2C) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 0x30) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, s16 *, 0x34) = 0;
                M2C_FIELD(var_r3, s16 *, 0x36) = 0;
                M2C_FIELD(var_r3, s16 *, 0x38) = 0;
                M2C_FIELD(var_r3, f32 *, 0x3C) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 0x40) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 0x44) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, s16 *, 0x48) = 0;
                M2C_FIELD(var_r3, s16 *, 0x4A) = 0;
                M2C_FIELD(var_r3, s16 *, 0x4C) = 0;
                M2C_FIELD(var_r3, f32 *, 0x50) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 0x54) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 0x58) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, s16 *, 0x5C) = 0;
                M2C_FIELD(var_r3, s16 *, 0x5E) = 0;
                M2C_FIELD(var_r3, s16 *, 0x60) = 0;
                M2C_FIELD(var_r3, f32 *, 0x64) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 0x68) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 0x6C) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, s16 *, 0x70) = 0;
                M2C_FIELD(var_r3, s16 *, 0x72) = 0;
                M2C_FIELD(var_r3, s16 *, 0x74) = 0;
                M2C_FIELD(var_r3, f32 *, 0x78) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 0x7C) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 0x80) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, s16 *, 0x84) = 0;
                M2C_FIELD(var_r3, s16 *, 0x86) = 0;
                M2C_FIELD(var_r3, s16 *, 0x88) = 0;
                M2C_FIELD(var_r3, f32 *, 0x8C) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 0x90) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 0x94) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, s16 *, 0x98) = 0;
                M2C_FIELD(var_r3, s16 *, 0x9A) = 0;
                M2C_FIELD(var_r3, s16 *, 0x9C) = 0;
                var_r3 += 0xA0;
                var_ctr_4 -= 1;
            } while (var_ctr_4 != 0);
            var_r4 &= 7;
            if (var_r4 != 0) {
                goto block_46;
            }
        } else {
block_46:
            var_ctr_5 = var_r4;
            do {
                M2C_FIELD(var_r3, f32 *, 0) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 4) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, f32 *, 8) = (f32) lbl_80388658;
                M2C_FIELD(var_r3, s16 *, 0xC) = 0;
                M2C_FIELD(var_r3, s16 *, 0xE) = 0;
                M2C_FIELD(var_r3, s16 *, 0x10) = 0;
                var_r3 += 0x14;
                var_ctr_5 -= 1;
            } while (var_ctr_5 != 0);
        }
    }
    return (u32) (s8) M2C_FIELD(temp_r20, u8 *, 1);
}
