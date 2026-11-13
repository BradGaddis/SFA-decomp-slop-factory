#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern "C" f32 lbl_803861C0;
extern "C" void *lbl_80386AF0;
extern "C" f32 lbl_803898F0;
extern "C" const f32 lbl_803898F4;
extern "C" f32 lbl_803898F8;
extern "C" f64 lbl_80389908;

extern "C" void fn_800EE27C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f64 spC8;
    f64 spC0;
    f32 spB8;
    f32 sp9C;
    f32 sp98;
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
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
    s32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 *var_r18_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f14_3;
    f32 temp_f15;
    f32 temp_f15_2;
    f32 temp_f16;
    f32 temp_f16_2;
    f32 temp_f16_3;
    f32 temp_f17;
    f32 temp_f18;
    f32 temp_f18_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f26_3;
    s32 var_r10_7;
    f32 temp_f27_2;
    f32 temp_f27_3;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 var_f0;
    f32 var_f10;
    f32 var_f11;
    f32 var_f12;
    f32 var_f16;
    f32 var_f18;
    f32 var_f19;
    f32 var_f1;
    f32 var_f20;
    f32 var_f22;
    f32 var_f23;
    f32 var_f2;
    f32 var_f3;
    f32 var_f4;
    f32 var_f5;
    f32 var_f6;
    f32 var_f7;
    f32 var_f8;
    f32 var_f9;
    s32 temp_r18;
    s32 temp_r26;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r10_3;
    s32 var_r10_4;
    s32 var_r30;
    s32 var_r10_6;
    f32 temp_f27;
    s32 var_r10_8;
    s32 var_r12;
    s32 var_r27;
    s32 var_r28;
    s32 var_r10_5;
    s32 var_r31;
    s32 var_r9;
    s8 *temp_r20_2;
    s8 *temp_r22;
    s8 *temp_r24;
    s8 *temp_r24_2;
    s8 *temp_r24_3;
    s8 *temp_r24_4;
    s8 *temp_r24_5;
    s8 *temp_r24_6;
    s8 *temp_r24_7;
    s8 *temp_r25;
    s8 *temp_r25_2;
    s8 *temp_r25_3;
    s8 *temp_r6;
    s8 *temp_r6_2;
    u32 temp_r20;
    u32 temp_r7;
    u8 *var_r11;
    u8 temp_r29;
    u8 temp_r6_3;
    u8 var_r19_2;
    void *temp_r8;
    void *var_r18;
    void *var_r19;
    void *var_r6;
    void *var_r6_2;
    u8 *var_r8;

    u8 *unksp33;
    temp_r8 = M2C_FIELD(arg0, void **, 0x30);
    var_r11 = (unsigned char *) (arg0 + 0x34);
    var_r9 = 0;
    var_r28 = 0;
    spC8 = (f64) (lbl_803898F0 * lbl_803898F0);
    var_r27 = 0;
    var_r10 = 0;
    var_r12 = 0;
    var_f12 = M2C_FIELD(arg0, f32 *, 0x28);
    spC0 = lbl_80389908;
    sp30 = M2C_FIELD(arg0, s32 *, 8);
    spB8 = (M2C_FIELD(temp_r8, f32 *, 0x20) * (f32) M2C_FIELD(temp_r8, u8 *, 0x31)) / lbl_803898F8;
loop_56:
    if (var_r12 < (s32) M2C_FIELD(arg0, s32 *, 0x178)) {
        temp_r7 = M2C_FIELD(arg0, u32 *, 0x174);
        unksp33 = 0;
        if (temp_r7 != 0U) {
            var_r6 = (void *) (temp_r7 + var_r27);
        } else {
            var_r6 = (void *) (M2C_FIELD(arg0 + (var_r28 + 0x84), M2C_UNK *, 0));
        }
        temp_f0 = M2C_FIELD(var_r6, f32 *, 0);
        temp_f1 = M2C_FIELD(var_r6, f32 *, 4);
        temp_f7 = (f32) M2C_FIELD(arg0, s32 *, 0x1DC);
        temp_f2 = M2C_FIELD(var_r6, f32 *, 8);
        if (temp_r7 != 0U) {
            var_r6_2 = (void *) (temp_r7 + ((var_r9 + 1) * 0xC));
        } else {
            var_r6_2 = (void *) (M2C_FIELD(arg0 + (var_r28 + 0x88), M2C_UNK *, 0));
        }
        var_r10_2 = var_r10 + 1;
        temp_f6 = M2C_FIELD(var_r6_2, f32 *, 8) - temp_f2;
        temp_f8 = M2C_FIELD(var_r6_2, f32 *, 4) - temp_f1;
        temp_f5 = M2C_FIELD(var_r6_2, f32 *, 0) - temp_f0;
        *((s32 *) &sp90) = temp_f6;
        *((s32 *) &sp88) = temp_f5;
        var_f5 = (f32) temp_f6 / temp_f7;
        sp8C = temp_f8;
        var_f3 = (f32) temp_f5 / temp_f7;
        var_f4 = (f32) temp_f8 / temp_f7;
        if (var_r10_2 >= 8) {
            var_r10_2 = 0;
        }
        var_r10_3 = var_r10_2 + 1;
        if (var_r10_3 >= 8) {
            var_r10_3 = 0;
        }
        var_r10_4 = var_r10_3 + 1;
        if (var_r10_4 >= 8) {
            var_r10_4 = 0;
        }
        var_r10_5 = var_r10_4 + 1;
        var_f6 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) + ((temp_f2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20)) + ((temp_f0 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0)) + (temp_f1 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10))));
        var_f7 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) + ((temp_f2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24)) + ((temp_f0 * M2C_FIELD(&lbl_802FA0B0, f32 *, 4)) + (temp_f1 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14))));
        var_f8 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) + ((temp_f2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28)) + ((temp_f0 * M2C_FIELD(&lbl_802FA0B0, f32 *, 8)) + (temp_f1 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18))));
        temp_f0_2 = temp_f0 + var_f3;
        temp_f1_2 = temp_f1 + var_f4;
        temp_f2_2 = temp_f2 + var_f5;
        if (var_r10_5 >= 8) {
            var_r10_5 = 0;
        }
        var_r10_6 = var_r10_5 + 1;
        if (var_r10_6 >= 8) {
            var_r10_6 = 0;
        }
        var_r10 = var_r10_6 + 1;
        if (var_r10 >= 8) {
            var_r10 = 0;
        }
        temp_f10 = temp_f1_2 + M2C_FIELD(arg0 + ((var_r10_5 * 0xC) + 0x17C), M2C_UNK *, 0);
        temp_f27 = temp_f0_2 + M2C_FIELD(arg0 + ((var_r10_4 * 0xC) + 0x17C), M2C_UNK *, 0);
  temp_r6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
         temp_f26 = temp_f2_2 + M2C_FIELD(arg0 + ((var_r10_6 * 0xC) + 0x17C), M2C_UNK *, 0);
        temp_f23 = (f32) temp_f10;
        temp_f18 = (f32) temp_f27;
        temp_f21 = (f32) temp_f26;
        var_f20 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) + ((temp_f21 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20)) + ((temp_f18 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0)) + (temp_f23 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10))));
        var_f19 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) + ((temp_f21 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24)) + ((temp_f18 * M2C_FIELD(&lbl_802FA0B0, f32 *, 4)) + (temp_f23 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14))));
        sp80 = temp_f10;
        var_f0 = temp_f0_2 + var_f3;
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6 + 1);
        var_f11 = lbl_803898F0;
        *temp_r6 = 0x98;
        var_f1 = temp_f1_2 + var_f4;
        var_f18 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) + ((temp_f21 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28)) + ((temp_f18 * M2C_FIELD(&lbl_802FA0B0, f32 *, 8)) + (temp_f23 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18))));
        var_f2 = temp_f2_2 + var_f5;
        sp7C = temp_f27;
        temp_r6_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        var_f9 = var_f6 - var_f20;
        sp84 = temp_f26;
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_2 + 2);
        var_f10 = var_f7 - var_f19;
        var_f23 = var_f20 - var_f6;
        var_f22 = var_f19 - var_f7;
        *temp_r6_2 = (s16) (((((*var_r11 - 1) * M2C_FIELD(arg0, s32 *, 0x1DC)) + 1) * 2) & 0xFFFE);
        var_r8 = (unsigned char *) (arg0 + var_r28);
        var_r31 = 0;
        var_r30 = 0;
loop_54:
        temp_r6_3 = *var_r11;
        if (var_r30 < (s32) (temp_r6_3 - 1)) {
            temp_r29 = var_r30 == (temp_r6_3 - 2);
loop_52:
            temp_r18 = M2C_FIELD(arg0, s32 *, 0x1DC);
            if (var_r31 <= temp_r18) {
                if (var_r31 != 0) {
                    var_f6 = var_f20;
                    var_f7 = var_f19;
                    var_f8 = var_f18;
                    var_f9 = var_f23 * lbl_803898F4;
                    var_f10 = var_f22 * lbl_803898F4;
                    var_f11 = lbl_803898F0 * lbl_803898F4;
                    if ((var_r31 == (s32) (temp_r18 - 1)) && (temp_r29 == 0)) {
                        temp_r20 = M2C_FIELD(arg0, u32 *, 0x174);
                        if (temp_r20 != 0U) {
                            var_r19 = (void *) (temp_r20 + ((var_r9 + 1) * 0xC));
                        } else {
                            var_r19 = M2C_FIELD(var_r8, void **, 0x88);
                        }
                        var_f0 = M2C_FIELD(var_r19, f32 *, 0);
                        var_f1 = M2C_FIELD(var_r19, f32 *, 4);
                        temp_f15 = (f32) temp_r18;
                        var_f2 = M2C_FIELD(var_r19, f32 *, 8);
                        if (temp_r20 != 0U) {
                            var_r18 = (void *) (temp_r20 + ((var_r9 + 2) * 0xC));
                        } else {
                            var_r18 = M2C_FIELD(var_r8, void **, 0x8C);
                        }
                        temp_f14 = M2C_FIELD(var_r18, f32 *, 8) - var_f2;
                        temp_f16 = M2C_FIELD(var_r18, f32 *, 4) - var_f1;
                        temp_f5_2 = M2C_FIELD(var_r18, f32 *, 0) - var_f0;
                        sp78 = temp_f14;
                        sp70 = temp_f5_2;
                        var_f5 = (f32) temp_f14 / temp_f15;
                        sp74 = temp_f16;
                        var_f3 = (f32) temp_f5_2 / temp_f15;
                        var_f4 = (f32) temp_f16 / temp_f15;
                    }
                    var_r10_7 = var_r10 + 1;
                    temp_f14_2 = M2C_FIELD(arg0 + ((var_r10 * 0xC) + 0x17C), M2C_UNK *, 0);
                    if (var_r10_7 >= 8) {
                        var_r10_7 = 0;
                    }
                    var_r10_8 = var_r10_7 + 1;
                    if (var_r10_8 >= 8) {
                        var_r10_8 = 0;
                    }
                    var_r10 = var_r10_8 + 1;
                    keep the source, add -opt nocse so 8 is reloaded per chain {
                        var_r10 = 0;
                    }
                    var_r19_2 = 0;
                    if ((var_r31 == (s32) (M2C_FIELD(arg0, s32 *, 0x1DC) - 1)) && (temp_r29 != 0)) {
                        var_r19_2 = 1;
                    }
                    if (var_r19_2 != 0) {
                        var_r18_2 = &sp64;
                        sp64 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) + ((var_f2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20)) + ((var_f0 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0)) + (var_f1 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10))));
                        sp68 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) + ((var_f2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24)) + ((var_f0 * M2C_FIELD(&lbl_802FA0B0, f32 *, 4)) + (var_f1 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14))));
                        sp6C = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) + ((var_f2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28)) + ((var_f0 * M2C_FIELD(&lbl_802FA0B0, f32 *, 8)) + (var_f1 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18))));
                    } else {
                        temp_f28 = var_f1 + M2C_FIELD(arg0 + ((var_r10_7 * 0xC) + 0x17C), M2C_UNK *, 0);
                        temp_f29 = var_f0 + temp_f14_2;
                        temp_f27_2 = var_f2 + M2C_FIELD(arg0 + ((var_r10_8 * 0xC) + 0x17C), M2C_UNK *, 0);
                        temp_f20 = (f32) temp_f28;
                        temp_f18_2 = (f32) temp_f29;
                        temp_f26_2 = (f32) temp_f27_2;
                        sp58 = temp_f29;
                        sp5C = temp_f28;
                        sp60 = temp_f27_2;
                        var_r18_2 = &sp4C;
                        sp4C = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) + ((temp_f26_2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20)) + ((temp_f18_2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0)) + (temp_f20 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10))));
                        sp50 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) + ((temp_f26_2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24)) + ((temp_f18_2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 4)) + (temp_f20 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14))));
                        sp54 = M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) + ((temp_f26_2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28)) + ((temp_f18_2 * M2C_FIELD(&lbl_802FA0B0, f32 *, 8)) + (temp_f20 * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18))));
                    }
                    var_f20 = M2C_FIELD(var_r18_2, f32 *, 0);
                    var_f0 += var_f3;
                    var_f19 = M2C_FIELD(var_r18_2, f32 *, 4);
                    var_f1 += var_f4;
                    var_f2 += var_f5;
                    var_f23 = var_f20 - var_f6;
                    var_f22 = var_f19 - var_f7;
                    var_f18 = M2C_FIELD(var_r18_2, f32 *, 8);
                    if ((var_r31 == (s32) M2C_FIELD(arg0, s32 *, 0x1DC)) && (temp_r29 != 0)) {
                        unksp33 = 0;
                    }
                }
                temp_f24 = M2C_FIELD(arg0, f32 *, 0x1C);
                sp40 = var_f23 - var_f9;
                sp44 = var_f22 - var_f10;
                sp94 = sp40;
                sp98 = sp44;
                sp48 = lbl_803898F0 - var_f11;
                temp_f16_2 = (f32) -sp94;
                temp_f15_2 = (f32) sp98;
                sp94 = sp98;
                sp98 = temp_f16_2;
                sp9C = sp48;
                sp9C = lbl_803898F0;
                temp_f14_3 = (f32) spC8 + ((temp_f15_2 * temp_f15_2) + (temp_f16_2 * temp_f16_2));
                if (temp_f14_3 != lbl_803898F0) {
                    var_f16 = (f32) __frsqrte(temp_f14_3);
                } else {
                    var_f16 = lbl_803898F0;
                }
                temp_f26_3 = sp94 * var_f16;
                temp_f27_3 = sp98 * var_f16;
                sp24 = var_f8;
                temp_r20_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                sp20 = lbl_803898F0;
                temp_f29_2 = (f32) temp_f26_3 * temp_f24;
                temp_f30 = (f32) temp_f27_3 * temp_f24;
                temp_f28_2 = sp9C * var_f16;
                sp1C = var_f12;
                temp_f16_3 = (f32) temp_f29_2;
                temp_f17 = (f32) temp_f30;
                sp10 = var_f8;
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r20_2 + 4);
                sp2C = var_f6 + temp_f16_3;
                sp28 = var_f7 + temp_f17;
                *temp_r20_2 = sp2C;
                sp18 = var_f6 - temp_f16_3;
                temp_r22 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                sp14 = var_f7 - temp_f17;
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r22 + 4);
                *temp_r22 = sp28;
                temp_r24 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                sp34 = temp_f26_3;
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r24 + 4);
                *temp_r24 = sp24;
                sp38 = temp_f27_3;
                temp_r24_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                sp3C = temp_f28_2;
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r24_2 + 4);
                *temp_r24_2 = sp30;
                sp94 = temp_f29_2;
                temp_r24_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                sp98 = temp_f30;
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r24_3 + 4);
                *temp_r24_3 = sp20;
                sp9C = (f32) temp_f28_2 * temp_f24;
                temp_r24_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r24_4 + 4);
                *temp_r24_4 = sp1C;
                temp_r24_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r24_5 + 4);
                *temp_r24_5 = sp18;
                temp_r24_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r24_6 + 4);
                *temp_r24_6 = sp14;
                temp_r24_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r24_7 + 4);
                *temp_r24_7 = sp10;
                sp8 = var_f12;
                var_f12 += (M2C_FIELD(arg0, f32 *, 0x24) * ((M2C_FIELD(temp_r8, f32 *, 0x24) * (f32) M2C_FIELD(temp_r8, u8 *, 0x33)) / lbl_803898F8)) / (f32) M2C_FIELD(arg0, s32 *, 0x1DC);
                temp_r25 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r25 + 4);
                *temp_r25 = sp30;
                spC = spB8;
                temp_r25_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r25_2 + 4);
                *temp_r25_2 = spC;
                temp_r25_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r25_3 + 4);
                *temp_r25_3 = sp8;
                if (var_r31 == 0) {
                    temp_r26 = (s32) (M2C_FIELD(arg0, u8 *, 0xB) * M2C_FIELD(arg0, u8 *, 0x20)) >> 8;
                    unksp33 = (unsigned char *) ((s8) temp_r26);
                    unksp33 = (unsigned char *) ((s8) ((f32) (u8) temp_r26 * lbl_803861C0));
                }
                var_r31 += 1;
                goto loop_52;
            }
            var_r31 = 1;
            var_r30 += 1;
            var_r8 += 4;
            var_r9 += 1;
            var_r28 += 4;
            var_r27 += 0xC;
            goto loop_54;
        }
        var_r12 += 1;
        var_r11 += 4;
        var_r9 += 1;
        var_r28 += 4;
        var_r27 += 0xC;
        goto loop_56;
    }
}
