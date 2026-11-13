#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800139B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D6B68(f32);
extern "C" M2C_UNK fn_800D6CA0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D9760(M2C_UNK, f32, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800DC318(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8018898C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801EF254(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80212980;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA270;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern "C" f32 lbl_803861C0;
extern "C" M2C_UNK lbl_803861C4;
extern "C" void *lbl_803861D8;
extern "C" void *lbl_803861DC;
extern "C" void *lbl_803861E0;
extern "C" M2C_UNK ********lbl_803861E4;
extern "C" void *lbl_80386AF0;
extern "C" f32 lbl_803894F0;
extern "C" const f32 lbl_803894F4;
extern "C" const f64 lbl_80389518;
extern "C" const f32 lbl_80389520;
extern "C" const f32 lbl_80389524;
extern "C" f32 lbl_80389528;
extern "C" const f32 lbl_8038952C;
extern "C" const f32 lbl_80389530;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [-0x7c8, -0x7c4, -0x7b8, -0x7b4, -0x7a8, -0x7a4, -0x798, -0x794, -0x788, -0x784, -0x778, -0x774, -0x768, -0x764, -0x758, -0x754, -0x748, -0x744, -0x738, -0x734, -0x728, -0x724, -0x718, -0x714, -0x708, -0x704, 0x814, 0x818, 0x81c, 0x820, 0x824, 0x828, 0x82c, 0x830, 0x834, 0x840, 0x844, 0x850, 0x854, 0x860, 0x864, 0x870, 0x874, 0x880, 0x884, 0x890, 0x894, 0x8a0, 0x8a4, 0x8b0, 0x8b4, 0x8c0, 0x8c4, 0x8d0, 0x8d4, 0x8e0, 0x8e4, 0x8f0, 0x8f4], gap at: -0x7c0. */
    extern M2C_UNK fn_800DC5B8;
extern "C" u32 fn_800DC5BC(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    M2C_UNK ********var_r9_2;
    M2C_UNK *var_r26;
    M2C_UNK *var_r26_2;
    M2C_UNK *var_r27;
    M2C_UNK *var_r27_2;
    M2C_UNK *var_r28;
    M2C_UNK *var_r7;
    M2C_UNK *var_r9;
    f32 *var_r10;
    f32 *var_r28_2;
    f32 *var_r4;
    f32 *var_r8;
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_11;
    f32 temp_f0_12;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f19;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f23;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    s8 *temp_r5_5;
    f32 temp_f5_5;
    f32 temp_f5_6;
    f32 temp_f5_7;
    f32 temp_f5_8;
    f32 var_f27;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    f32 var_f1;
    f32 var_f23;
    f32 temp_f6;
    f32 var_f28;
    f32 var_f29;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f2_4;
    f32 var_f2_5;
    f32 var_f2_6;
    f32 var_f2_7;
    f32 var_f31;
    f32 var_f3;
    f32 var_f3_2;
    f32 var_f4;
    f32 var_f5;
    f32 var_f6;
    f32 var_f7;
    f32 var_f8;
    f64 var_f0;
    f64 var_f1_2;
    f64 var_f1_3;
    s32 *var_r7_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r29;
    s32 temp_r7_4;
    s32 temp_r8_2;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_r10_2;
    s32 var_r11;
    s32 var_r25;
    s32 var_r25_2;
    s32 var_r30;
    s32 var_r6;
    s8 *temp_r5_2;
    s8 *temp_r5_3;
    s8 *temp_r5_4;
    f32 temp_f5_4;
    s8 *temp_r5_6;
    u32 unksp55C;
    s8 *temp_r7_11;
    s8 *temp_r7_12;
    s8 *temp_r7_13;
    s8 *temp_r7_5;
    s8 *temp_r7_6;
    s8 *temp_r7_7;
    s8 *temp_r7_8;
    s8 *temp_r7_9;
    u8 temp_r0_4;
    u32 temp_r31;
    u32 var_ctr_4;
    u32 var_r3;
    u32 var_r8_2;
    u8 temp_r5;
    u8 temp_r6;
    u8 temp_r7;
    u8 temp_r7_2;
    u8 temp_r7_3;
    u8 var_r0;
    void *temp_r8;

    u32 unksp20C;
    u32 unkspE0;
    u32 unkspD8;
    s8 *temp_r7_10;
    u32 unkspCC;
    u32 unkspDC;
    u32 unksp108;
    u32 unksp38;
    u32 unksp36;
    u32 unksp34;
    u32 unksp564;
    u32 unksp560;
    u32 unksp550;
    u32 unkspD4;
    u32 unkspD0;
    u32 unksp9C;
    u32 unkspB4;
    u32 unksp12C;
    u32 unksp11C;
    u32 unksp120;
    u32 unksp118;
    u32 unksp114;
    u32 unksp558;
    u32 unksp554;
    u32 unksp94;
    u32 unkspA0;
    u32 unkspB8;
    u32 unksp130;
    u32 unksp90;
    u32 unksp124;
    u32 unkspA8;
    u32 unkspC0;
    u32 unkspBC;
    u32 unksp134;
    u32 unkspAC;
    u32 unkspC4;
    u32 unksp128;
    u32 unksp10C;
    u32 unksp104;
    u32 unksp100;
    u32 unkspFC;
    u32 unkspB0;
    u32 unkspC8;
    u32 unksp98;
    u32 unkspA4;
    u32 unksp110;
    u32 unksp568;
    u32 unksp56C;
    u32 unksp138;
    u32 unksp2E0;
    u32 unksp8C;
    u32 unksp88;
    u32 unksp84;
    u32 unkspF8;
    u32 unkspF4;
    u32 unkspF0;
    u32 unksp80;
    u32 unksp7C;
    u32 unksp78;
    u32 unksp570;
    u32 unksp48;
    u32 unksp5C;
    u32 unksp58;
    u32 unksp54;
    u32 unksp68;
    u32 unksp64;
    u32 unksp60;
    u32 unksp74;
    u32 unksp70;
    u32 unksp6C;
    u32 unksp33;
    u32 unksp30;
    u32 unksp50;
    u32 unksp4C;
    u32 unksp40;
    u32 unksp3C;
    u32 unksp24;
    u32 unksp28;
    u32 unksp2C;
    u32 unksp32;
    u32 unksp31;
    u32 unksp14;
    u32 unksp18;
    u32 unksp44;
    u32 unksp1C;
    u32 unksp20;
    u32 unkspE8;
    u32 unkspE4;
    u32 unksp8;
    u32 unkspC;
    u32 unksp10;
    u32 unkspEC;
    *((s32 *) &var_r3) = arg0;
    temp_r31 = var_r3;
    var_f31 = lbl_803894F0;
    temp_f0 = M2C_FIELD(lbl_803861E0, f32 *, 0x68);
    if (!(((u32) ((s32)0) >> 0x1EU) & 1)) {

    } else {
        temp_f1 = M2C_FIELD(temp_r31, f32 *, 0);
        ((s32)0);
        if (temp_f1 == temp_f0) {
            var_f31 = lbl_803894F4;
        } else {
            var_f31 = temp_f1 / temp_f0;
        }
    }
    if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x70) == 0) {
        var_r30 = 2;
    } else if (M2C_FIELD(temp_r31, u8 *, 4) & 4) {
        var_r3 = (u32) M2C_FIELD(temp_r31 + (M2C_FIELD(lbl_803861DC, u8 *, 0x55) + 9), M2C_UNK *, 0);
        var_r30 = var_r3 + 2;
    } else {
        var_r3 = (u32) M2C_FIELD(temp_r31 + (M2C_FIELD(lbl_803861DC, u8 *, 0x55) + 9), M2C_UNK *, 0);
        var_r30 = var_r3 + 1;
    }
    if (var_r30 > 1) {
        temp_r7 = M2C_FIELD(lbl_803861E0, u8 *, 0x72);
        temp_r0 = 3 - temp_r7;
        temp_r29 = temp_r7 & ~((temp_r0 - temp_r0) - !M2C_CARRY);
        fn_801EF254((u32) &unksp55C, (u32) fn_800DC5B8, 0U, 0xCU, 0x35U);
        if (temp_r29 == 0) {
            var_r28 = (int *) (&unksp55C);
            var_r27 = var_r28;
            var_r25 = 0;
loop_14:
            if (var_r25 < var_r30) {
                fn_800DC318((u32) &unkspD8, temp_r31, (u32) var_r25);
                var_r25 += 1;
                M2C_FIELD(var_r27, f32 *, 0) = (f32) (M2C_FIELD(&lbl_802FA2B0, f32 *, 0x30) + ((unkspE0 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20)) + ((unkspD8 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0)) + (unkspDC * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10)))));
                M2C_FIELD(var_r27, f32 *, 4) = (f32) (M2C_FIELD(&lbl_802FA2B0, f32 *, 0x34) + ((unkspE0 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24)) + ((unkspD8 * M2C_FIELD(&lbl_802FA2B0, f32 *, 4)) + (unkspDC * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14)))));
                M2C_FIELD(var_r27, f32 *, 8) = (f32) (M2C_FIELD(&lbl_802FA2B0, f32 *, 0x38) + ((unkspE0 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28)) + ((unkspD8 * M2C_FIELD(&lbl_802FA2B0, f32 *, 8)) + (unkspDC * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18)))));
                var_r27 += 0xC;
                goto loop_14;
            }
            if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x10) {
                var_r4 = (float *) (&unksp20C);
                var_ctr = var_r30;
                if (var_r30 > 0) {
                    do {
                        temp_f3 = M2C_FIELD(var_r28, f32 *, 8);
                        temp_f6 = M2C_FIELD(&lbl_802FA270, f32 *, 0x2C) * temp_f3;
                        *var_r4 = M2C_FIELD(var_r28, f32 *, 8);
                        if (temp_f6 != lbl_803894F0) {
                            M2C_FIELD(var_r28, f32 *, 0) = (f32) (((M2C_FIELD(&lbl_802FA270, f32 *, 0) * M2C_FIELD(var_r28, f32 *, 0)) + (M2C_FIELD(&lbl_802FA270, f32 *, 0x20) * temp_f3)) / temp_f6);
                            M2C_FIELD(var_r28, f32 *, 4) = (f32) (((M2C_FIELD(&lbl_802FA270, f32 *, 0x14) * M2C_FIELD(var_r28, f32 *, 4)) + (M2C_FIELD(&lbl_802FA270, f32 *, 0x24) * temp_f3)) / temp_f6);
                            M2C_FIELD(var_r28, f32 *, 8) = (f32) (((M2C_FIELD(&lbl_802FA270, f32 *, 0x28) * temp_f3) + M2C_FIELD(&lbl_802FA270, f32 *, 0x38)) / temp_f6);
                        } else {
                            M2C_FIELD(var_r28, f32 *, 0) = (f32) lbl_803894F0;
                            M2C_FIELD(var_r28, f32 *, 4) = (f32) lbl_803894F0;
                            M2C_FIELD(var_r28, f32 *, 8) = (f32) lbl_803894F0;
                        }
                        var_r28 += 0xC;
                        var_r4 += 4;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
            }
        } else {
            var_r26 = (int *) (&unksp55C);
            var_r25_2 = 0;
loop_24:
            if (var_r25_2 < var_r30) {
                fn_800DC318((u32) &unkspCC, temp_r31, (u32) var_r25_2);
                var_r25_2 += 1;
                M2C_FIELD(var_r26, f32 *, 0) = unkspCC;
                M2C_FIELD(var_r26, f32 *, 4) = unkspD0;
                M2C_FIELD(var_r26, f32 *, 8) = unkspD4;
                var_r26 += 0xC;
                goto loop_24;
            }
        }
        temp_r0_2 = var_r30 * 0xC;
        *(&unksp55C + temp_r0_2) = *(&unksp550 + temp_r0_2);
        *(&unksp560 + temp_r0_2) = *(&unksp554 + temp_r0_2);
        *(&unksp564 + temp_r0_2) = *(&unksp558 + temp_r0_2);
        temp_r8 = M2C_FIELD(lbl_803861E0, void **, 0x64);
        temp_r7_2 = M2C_FIELD(temp_r8, u8 *, 0x34);
        if (temp_r7_2 > 1U) {
            temp_f6_2 = M2C_FIELD(temp_r8, f32 *, 0x24);
            var_f8 = temp_f6_2;
            temp_r6 = M2C_FIELD(temp_r8, u8 *, 0x35);
            var_f5 = M2C_FIELD(temp_r8, f32 *, 0x20);
            temp_f0_2 = (f32) M2C_FIELD(lbl_803861D8, u8 *, 0x1AA) + ((M2C_FIELD(temp_r31, f32 *, 0) * (f32) M2C_FIELD(lbl_803861E0, u8 *, 0x84)) + (f32) M2C_FIELD(temp_r31, u8 *, 6));
            var_f7 = temp_f6_2 * (f32) ((s32) ((s32) temp_f0_2 % temp_r7_2) / (s32) temp_r6);
            var_f6 = var_f5 * (f32) (((s32) temp_f0_2 % temp_r7_2) % temp_r6);
        } else {
            var_f7 = lbl_803894F0;
            var_f6 = var_f7;
            var_f5 = ((f32) M2C_FIELD(lbl_803861E0, u8 *, 0x86) * ((M2C_FIELD(temp_r8, f32 *, 0x20) * (f32) M2C_FIELD(temp_r8, u8 *, 0x31)) / lbl_80389528)) / lbl_80389528;
            var_f8 = ((f32) M2C_FIELD(lbl_803861E0, u8 *, 0x87) * ((M2C_FIELD(temp_r8, f32 *, 0x24) * (f32) M2C_FIELD(temp_r8, u8 *, 0x33)) / lbl_80389528)) / lbl_80389528;
        }
        temp_f30 = (f32) var_f5;
        temp_f3_2 = M2C_FIELD(lbl_803861E0, f32 *, 0x80);
        temp_f29 = (f32) var_f8;
        temp_f28 = (var_f5 * lbl_8038952C) + var_f6;
        temp_f27 = (var_f8 * lbl_8038952C) + var_f7;
        if (lbl_803894F0 == temp_f3_2) {
            var_f2 = M2C_FIELD(lbl_803861E0, f32 *, 0xAC);
        } else {
            ((s32)0);
            if (var_f31 == temp_f3_2) {
                temp_f2 = M2C_FIELD(lbl_803861E0, f32 *, 0xAC);
                var_f2 = ((var_f31 / temp_f3_2) * (M2C_FIELD(lbl_803861E0, f32 *, 0xB0) - temp_f2)) + temp_f2;
            } else {
                temp_f4 = M2C_FIELD(lbl_803861E0, f32 *, 0xB0);
                var_f2 = (((var_f31 - temp_f3_2) / (lbl_803894F4 - temp_f3_2)) * (M2C_FIELD(lbl_803861E0, f32 *, 0xB4) - temp_f4)) + temp_f4;
            }
        }
        unksp34 = 0;
        unksp36 = 0;
        unksp38 = (s16) ((lbl_80389520 * var_f2) / lbl_80389524);
        fn_800139B8((u32) &unksp108, (u32) &unksp34, 4U, 0U);
        temp_f4_2 = lbl_80389530 * unksp114;
        temp_f9 = lbl_80389530 * unksp118;
        temp_f0_3 = lbl_803894F0 * unksp120;
        temp_f12 = lbl_80389530 * unksp11C;
        temp_f20 = unksp12C + (temp_f0_3 + ((lbl_80389530 * unksp108) + temp_f4_2));
        temp_f31 = unksp12C + (temp_f0_3 + ((lbl_8038952C * unksp108) + temp_f4_2));
        unkspB4 = temp_f20;
        temp_f23 = (f32) temp_f20 * temp_f30;
        unksp9C = temp_f31;
        temp_f22 = (f32) temp_f31 * temp_f30;
        temp_f31_2 = unksp12C + (temp_f0_3 + ((lbl_803894F0 * unksp108) + (lbl_803894F4 * unksp114)));
        temp_f4_3 = (f32) temp_f23;
        unkspC0 = temp_f23;
        unkspA8 = temp_f22;
        temp_f19 = lbl_803894F0 * unksp124;
        unksp90 = temp_f31_2;
        temp_f10 = unksp130 + (temp_f19 + ((lbl_80389530 * unksp10C) + temp_f9));
        temp_f22_2 = unksp130 + (temp_f19 + ((lbl_8038952C * unksp10C) + temp_f9));
        temp_f9_2 = unksp130 + (temp_f19 + ((lbl_803894F0 * unksp10C) + (lbl_803894F4 * unksp118)));
        unkspB8 = temp_f10;
        unkspA0 = temp_f22_2;
        temp_f11 = (f32) temp_f10 * temp_f29;
        temp_f10_2 = (f32) temp_f22_2 * temp_f29;
        unksp94 = temp_f9_2;
        temp_f9_3 = lbl_803894F0 * unksp128;
        unkspC4 = temp_f11;
        unkspAC = temp_f10_2;
        temp_f9_4 = unksp134 + (temp_f9_3 + ((lbl_80389530 * unksp110) + temp_f12));
        temp_f7 = unksp134 + (temp_f9_3 + ((lbl_8038952C * unksp110) + temp_f12));
        temp_f5 = unksp134 + (temp_f9_3 + ((lbl_803894F0 * unksp110) + (lbl_803894F4 * unksp11C)));
        unkspBC = temp_f9_4;
        unkspA4 = temp_f7;
        temp_f3_3 = (f32) temp_f5;
        unksp98 = temp_f5;
        temp_f5_2 = (f32) temp_f7 * lbl_803894F0;
        unkspC8 = (f32) temp_f9_4 * lbl_803894F0;
        unkspB0 = temp_f5_2;
        var_f27 = (f32) temp_f31_2 * temp_f30;
        var_f28 = (f32) temp_f9_2 * temp_f29;
        var_f29 = temp_f3_3 * lbl_803894F0;
        fn_800D9760(var_f31, M2C_FIELD(lbl_803861E0, f32 *, 0x80), temp_f3_3, temp_f4_3, temp_f5_2);
        temp_r5 = M2C_FIELD(lbl_803861DC, u8 *, 0x53);
        unkspFC = unksp84;
        unksp100 = unksp88;
        unksp104 = unksp8C;
        if (temp_r5 != 0) {
            var_f2_2 = M2C_FIELD(temp_r31 + temp_r5, M2C_UNK *, 0);
        } else {
            var_f2_2 = M2C_FIELD(lbl_803861D8, f32 *, 0xE8);
        }
        temp_f30_2 = unkspFC * lbl_8038952C * var_f2_2;
        fn_801EF254((u32) &unksp2E0, (u32) fn_800DC5B8, 0U, 0xCU, 0x35U);
        var_r27_2 = (int *) (&unksp55C);
        var_r28_2 = (float *) (&unksp138);
        var_f3 = unksp56C;
        var_r26_2 = (int *) (&unksp2E0);
        var_f4 = unksp568 - unksp55C;
        var_f1 = unksp570;
        var_r3 = (u32) &lbl_802FA270;
        var_f2_3 = var_f3 - unksp560;
        unksp78 = var_f4;
        var_r7 = var_r27_2;
        unksp7C = var_f2_3;
        var_r8 = var_r28_2;
        var_r9 = var_r26_2;
        unksp80 = var_f1 - unksp564;
        var_r10 = (float *) (&unksp20C);
        var_r11 = 0;
        unkspF0 = unksp78;
        var_f23 = lbl_803894F0;
        unkspF4 = unksp7C;
        unkspF8 = unksp80;
        var_ctr_2 = var_r30;
        if (var_r30 > 0) {
            do {
                var_f4 = M2C_FIELD(var_r7, f32 *, 0xC) - M2C_FIELD(var_r7, f32 *, 0);
                temp_f0_4 = unkspF0;
                var_f2_3 = M2C_FIELD(var_r7, f32 *, 0x14);
                var_f3 = M2C_FIELD(var_r7, f32 *, 0x10) - M2C_FIELD(var_r7, f32 *, 4);
                temp_f5_3 = unkspF4;
                var_f1 = var_f2_3 - M2C_FIELD(var_r7, f32 *, 8);
                temp_f6_3 = unkspF8;
                unkspF0 = var_f4;
                unkspF4 = var_f3;
                unkspF8 = var_f1;
                switch (temp_r29) {                 /* irregular */
                default:
                    if (var_r11 != 0) {
                        temp_f3_4 = (temp_f0_4 * temp_f0_4) + (temp_f5_3 * temp_f5_3);
                        if (lbl_803894F0 == temp_f3_4) {
                            var_f1_2 = lbl_80389518;
                        } else {
                            var_f1_2 = (f64) temp_f3_4 * __frsqrte(temp_f3_4);
                        }
                        var_f23 = (f32) ((f64) var_f23 + var_f1_2);
                    }
                    var_f3 = lbl_8038952C;
                    var_f1 = lbl_803894F0;
                    *var_r8 = var_f23;
                    var_f2_3 = (f32) -((unkspF4 + temp_f5_3) * var_f3);
                    M2C_FIELD(var_r9, f32 *, 0) = var_f2_3;
                    M2C_FIELD(var_r9, f32 *, 4) = (f32) ((unkspF0 + temp_f0_4) * var_f3);
                    M2C_FIELD(var_r9, f32 *, 8) = var_f1;
                    temp_f5_4 = M2C_FIELD(var_r9, f32 *, 0);
                    if ((temp_f5_4 != var_f1) || (M2C_FIELD(var_r9, f32 *, 4) != var_f1)) {
                        var_r3 = (u32) lbl_803861E0;
                        if (M2C_FIELD(var_r3, u16 *, 0xA) & 0x10) {
                            var_r3 = (u32) &lbl_802FA270;
                            temp_f0_5 = M2C_FIELD(var_r9, f32 *, 4);
                            temp_f1_2 = M2C_FIELD(var_r9, f32 *, 8);
                            var_f3_2 = lbl_803894F0;
                            temp_f6_4 = (M2C_FIELD((u32) &lbl_802FA270, f32 *, 0) * temp_f30_2) / (M2C_FIELD((u32) &lbl_802FA270, f32 *, 0x2C) * *var_r10);
                            temp_f0_6 = (temp_f1_2 * temp_f1_2) + ((temp_f5_4 * temp_f5_4) + (temp_f0_5 * temp_f0_5));
                            if (temp_f0_6 != var_f3_2) {
                                var_f3_2 = (f32) __frsqrte(temp_f0_6);
                            }
                            temp_f5_5 = M2C_FIELD(var_r9, f32 *, 0) * var_f3_2;
                            var_f4 = M2C_FIELD(var_r9, f32 *, 4) * var_f3_2;
                            var_f3 = M2C_FIELD(var_r9, f32 *, 8) * var_f3_2;
                            unksp6C = temp_f5_5;
                            unksp70 = var_f4;
                            var_f2_3 = (f32) temp_f5_5 * temp_f6_4;
                            var_f1 = (f32) var_f4 * temp_f6_4;
                            unksp74 = var_f3;
                            M2C_FIELD(var_r9, f32 *, 0) = var_f2_3;
                            M2C_FIELD(var_r9, f32 *, 4) = var_f1;
                            M2C_FIELD(var_r9, f32 *, 8) = (f32) ((f32) var_f3 * temp_f6_4);
                        } else {
                            temp_f0_7 = M2C_FIELD(var_r9, f32 *, 4);
                            temp_f1_3 = M2C_FIELD(var_r9, f32 *, 8);
                            var_f2_4 = lbl_803894F0;
                            temp_f0_8 = (temp_f1_3 * temp_f1_3) + ((temp_f5_4 * temp_f5_4) + (temp_f0_7 * temp_f0_7));
                            if (temp_f0_8 != var_f2_4) {
                                var_f2_4 = (f32) __frsqrte(temp_f0_8);
                            }
                            temp_f5_6 = M2C_FIELD(var_r9, f32 *, 0) * var_f2_4;
                            var_f4 = M2C_FIELD(var_r9, f32 *, 4) * var_f2_4;
                            var_f3 = M2C_FIELD(var_r9, f32 *, 8) * var_f2_4;
                            unksp60 = temp_f5_6;
                            unksp64 = var_f4;
                            var_f2_3 = (f32) temp_f30_2 * temp_f5_6;
                            var_f1 = (f32) var_f4 * temp_f30_2;
                            unksp68 = var_f3;
                            M2C_FIELD(var_r9, f32 *, 0) = var_f2_3;
                            M2C_FIELD(var_r9, f32 *, 4) = var_f1;
                            M2C_FIELD(var_r9, f32 *, 8) = (f32) ((f32) var_f3 * temp_f30_2);
                        }
                    }
                    break;
                case 2:
                    if (var_r11 != 0) {
                        temp_f2_2 = (temp_f5_3 * temp_f5_3) + (temp_f6_3 * temp_f6_3);
                        if (lbl_803894F0 == temp_f2_2) {
                            var_f0 = lbl_80389518;
                        } else {
                            var_f0 = (f64) temp_f2_2 * __frsqrte(temp_f2_2);
                        }
                        var_f23 = (f32) ((f64) var_f23 + var_f0);
                    }
                    var_f2_3 = lbl_8038952C;
                    var_f3 = lbl_803894F0;
                    *var_r8 = var_f23;
                    M2C_FIELD(var_r9, f32 *, 0) = var_f3;
                    var_f1 = (f32) -((unkspF8 + temp_f6_3) * var_f2_3);
                    M2C_FIELD(var_r9, f32 *, 4) = var_f1;
                    M2C_FIELD(var_r9, f32 *, 8) = (f32) ((unkspF4 + temp_f5_3) * var_f2_3);
                    var_f4 = M2C_FIELD(var_r9, f32 *, 4);
                    if ((var_f4 != var_f3) || (M2C_FIELD(var_r9, f32 *, 8) != var_f3)) {
                        temp_f0_9 = M2C_FIELD(var_r9, f32 *, 0);
                        temp_f1_4 = M2C_FIELD(var_r9, f32 *, 8);
                        var_f2_5 = lbl_803894F0;
                        temp_f0_10 = (temp_f1_4 * temp_f1_4) + ((var_f4 * var_f4) + (temp_f0_9 * temp_f0_9));
                        if (temp_f0_10 != var_f2_5) {
                            var_f2_5 = (f32) __frsqrte(temp_f0_10);
                        }
                        temp_f5_7 = M2C_FIELD(var_r9, f32 *, 0) * var_f2_5;
                        var_f4 = M2C_FIELD(var_r9, f32 *, 4) * var_f2_5;
                        var_f3 = M2C_FIELD(var_r9, f32 *, 8) * var_f2_5;
                        unksp54 = temp_f5_7;
                        unksp58 = var_f4;
                        var_f2_3 = (f32) temp_f5_7 * temp_f30_2;
                        var_f1 = (f32) var_f4 * temp_f30_2;
                        unksp5C = var_f3;
                        M2C_FIELD(var_r9, f32 *, 0) = var_f2_3;
                        M2C_FIELD(var_r9, f32 *, 4) = var_f1;
                        M2C_FIELD(var_r9, f32 *, 8) = (f32) ((f32) var_f3 * temp_f30_2);
                    }
                    break;
                case 3:
                    if (var_r11 != 0) {
                        temp_f3_5 = (temp_f0_4 * temp_f0_4) + (temp_f6_3 * temp_f6_3);
                        if (lbl_803894F0 == temp_f3_5) {
                            var_f1_3 = lbl_80389518;
                        } else {
                            var_f1_3 = (f64) temp_f3_5 * __frsqrte(temp_f3_5);
                        }
                        var_f23 = (f32) ((f64) var_f23 + var_f1_3);
                    }
                    var_f1 = lbl_803894F0;
                    *var_r8 = var_f23;
                    var_f2_3 = (f32) -((unkspF8 + temp_f6_3) * lbl_8038952C);
                    M2C_FIELD(var_r9, f32 *, 0) = var_f2_3;
                    M2C_FIELD(var_r9, f32 *, 4) = var_f1;
                    M2C_FIELD(var_r9, f32 *, 8) = (f32) ((unkspF0 + temp_f0_4) * lbl_8038952C);
                    var_f3 = M2C_FIELD(var_r9, f32 *, 0);
                    if ((var_f3 != var_f1) || (M2C_FIELD(var_r9, f32 *, 8) != var_f1)) {
                        temp_f0_11 = M2C_FIELD(var_r9, f32 *, 4);
                        temp_f1_5 = M2C_FIELD(var_r9, f32 *, 8);
                        var_f2_6 = lbl_803894F0;
                        temp_f0_12 = (temp_f1_5 * temp_f1_5) + ((var_f3 * var_f3) + (temp_f0_11 * temp_f0_11));
                        if (temp_f0_12 != var_f2_6) {
                            var_f2_6 = (f32) __frsqrte(temp_f0_12);
                        }
                        temp_f5_8 = M2C_FIELD(var_r9, f32 *, 0) * var_f2_6;
                        var_f4 = M2C_FIELD(var_r9, f32 *, 4) * var_f2_6;
                        var_f3 = M2C_FIELD(var_r9, f32 *, 8) * var_f2_6;
                        unksp48 = temp_f5_8;
                        unksp4C = var_f4;
                        var_f2_3 = (f32) temp_f5_8 * temp_f30_2;
                        var_f1 = (f32) var_f4 * temp_f30_2;
                        unksp50 = var_f3;
                        M2C_FIELD(var_r9, f32 *, 0) = var_f2_3;
                        M2C_FIELD(var_r9, f32 *, 4) = var_f1;
                        M2C_FIELD(var_r9, f32 *, 8) = (f32) ((f32) var_f3 * temp_f30_2);
                    }
                    break;
                }
                var_r7 += 0xC;
                var_r8 += 4;
                var_r9 += 0xC;
                var_r10 += 4;
                var_r11 += 1;
                var_ctr_2 -= 1;
            } while (var_ctr_2);
        }
        if (lbl_803894F0 != var_f23) {
            if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x20) {
                var_f27 = (f32) ((f64) var_f27 / (f64) var_f23);
                var_f28 = (f32) ((f64) var_f28 / (f64) var_f23);
                var_f29 = (f32) ((f64) var_f29 / (f64) var_f23);
            }
            if (M2C_FIELD(lbl_803861D8, u16 *, 0x44) & 8) {
                fn_800D6CA0((u32) lbl_803861DC, var_f1, var_f2_3, var_f3, var_f4);
            }
            if (temp_r29 == 0) {
                fn_8018898C((u32) &lbl_80212980, 0U, ((s32)0), ((s32)0));
            } else {
                fn_8018898C((u32) &lbl_802FA2B0, 0U, ((s32)0), ((s32)0));
            }
            temp_r5_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            var_r6 = 0;
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_2 + 1);
            *temp_r5_2 = 0x98;
            temp_r5_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_3 + 2);
            *temp_r5_3 = (s16) ((var_r30 * 2) & 0xFFFE);
loop_108:
            if (var_r6 < var_r30) {
                var_r0 = 0;
                temp_r7_3 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
                if ((temp_r7_3 != 0) && (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0)) {
                    var_r0 = 1;
                }
                if (var_r0 != 0) {
                    temp_r8_2 = temp_r7_3 + 1;
                    var_r10_2 = (var_r6 + M2C_FIELD(temp_r31 + (M2C_FIELD(lbl_803861DC, u8 *, 0x55) + 8), M2C_UNK *, 0)) % temp_r8_2;
                    if (temp_r8_2 <= 2) {
                        var_r7_2 = (int *) (temp_r31 + (M2C_FIELD(lbl_803861DC, u8 *, 0x57) + (var_r10_2 * 4)));
                    } else {
                        var_r8_2 = (u32) var_r10_2 / 11U;
                        var_r9_2 = lbl_803861E4;
                        if (var_r10_2 >= 0xB) {
                            temp_r7_4 = (u32) var_r10_2 / 88;
                            temp_r0_3 = var_r8_2 * -0xB;
                            var_ctr_3 = temp_r7_4;
                            if (temp_r7_4 != 0) {
                                do {
                                    var_r9_2 = (int ********) (********var_r9_2);
                                    var_ctr_3 -= 1;
                                } while (var_ctr_3 != 0);
                                var_r8_2 &= 7;
                                if (var_r8_2 != 0) {
                                    goto block_97;
                                }
                            } else {
block_97:
                                var_ctr_4 = var_r8_2;
                                do {
                                    var_r9_2 = (M2C_UNK ********) *var_r9_2;
                                    var_ctr_4 -= 1;
                                } while (var_ctr_4 != 0);
                            }
                            var_r10_2 += temp_r0_3;
                        }
                        var_r7_2 = &M2C_FIELD(&var_r9_2[var_r10_2], s32 *, 0x9E);
                    }
                } else {
                    var_r7_2 = (int *) (temp_r31 + M2C_FIELD(lbl_803861DC, u8 *, 0x57));
                }
                unksp30 = *var_r7_2;
                if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x200) {
                    var_f2_7 = lbl_803861C0 * (lbl_803894F4 - (*var_r28_2 / var_f23));
                } else {
                    var_f2_7 = lbl_803861C0;
                }
                temp_r0_4 = (s8) ((f32) unksp33 * var_f2_7);
                unksp33 = temp_r0_4;
                if ((u32) (M2C_FIELD(&lbl_803861C4, s32 *, 0) + 0x10000) != -1U) {
                    unksp30 = (s8) ((s32) (unksp30 * (u8) M2C_FIELD(&lbl_803861C4, s32 *, 0)) >> 8);
                    unksp31 = (s8) ((s32) (unksp31 * M2C_FIELD(&lbl_803861C4, u8 *, 1)) >> 8);
                    unksp32 = (s8) ((s32) (unksp32 * M2C_FIELD(&lbl_803861C4, u8 *, 2)) >> 8);
                    unksp33 = (s8) ((s32) ((u8) temp_r0_4 * M2C_FIELD(&lbl_803861C4, u8 *, 3)) >> 8);
                }
                temp_f7_2 = *var_r28_2;
                temp_r5_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                unksp2C = M2C_FIELD(var_r27_2, f32 *, 0) + M2C_FIELD(var_r26_2, f32 *, 0);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_4 + 4);
                *temp_r5_4 = unksp2C;
                unksp28 = M2C_FIELD(var_r27_2, f32 *, 4) + M2C_FIELD(var_r26_2, f32 *, 4);
                temp_r7_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                unksp24 = M2C_FIELD(var_r27_2, f32 *, 8) + M2C_FIELD(var_r26_2, f32 *, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_5 + 4);
                *temp_r7_5 = unksp28;
                unksp3C = var_f27 * temp_f7_2;
                temp_r7_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                unksp40 = var_f28 * temp_f7_2;
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_6 + 4);
                *temp_r7_6 = unksp24;
                unkspE4 = unksp3C;
                temp_r7_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                unkspE8 = unksp40;
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_7 + 4);
                *temp_r7_7 = unksp30;
                unksp20 = temp_f4_3 + temp_f28 + unkspE4;
                temp_r7_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                unksp1C = (f32) temp_f11 + temp_f27 + unkspE8;
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_8 + 4);
                *temp_r7_8 = unksp20;
                unksp44 = var_f29 * temp_f7_2;
                temp_r7_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_9 + 4);
                *temp_r7_9 = unksp1C;
                temp_r7_10 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                unksp18 = M2C_FIELD(var_r27_2, f32 *, 0) - M2C_FIELD(var_r26_2, f32 *, 0);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_10 + 4);
                unksp14 = M2C_FIELD(var_r27_2, f32 *, 4) - M2C_FIELD(var_r26_2, f32 *, 4);
                *temp_r7_10 = unksp18;
                unkspEC = unksp44;
                temp_r7_11 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_11 + 4);
                *temp_r7_11 = unksp14;
                unksp10 = M2C_FIELD(var_r27_2, f32 *, 8) - M2C_FIELD(var_r26_2, f32 *, 8);
                temp_r7_12 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                var_r28_2 += 4;
                unkspC = (f32) temp_f22 + temp_f28 + unkspE4;
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_12 + 4);
                var_r27_2 += 0xC;
                var_r26_2 += 0xC;
                *temp_r7_12 = unksp10;
                var_r6 += 1;
                unksp8 = (f32) temp_f10_2 + temp_f27 + unkspE8;
                temp_r7_13 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_13 + 4);
                *temp_r7_13 = unksp30;
                temp_r5_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_5 + 4);
                *temp_r5_5 = unkspC;
                temp_r5_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_6 + 4);
                *temp_r5_6 = unksp8;
                goto loop_108;
            }
            var_r3 = (u32) lbl_803861D8;
            if (M2C_FIELD(var_r3, u16 *, 0x44) & 8) {
                /* add `extern f32 fn_800D6B68(s32);` at file scope if retail shows a bare `bl` with no conversion */
                var_r3 = fn_800D6B68(-M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) + (f32) (s8) M2C_FIELD(lbl_803861E0, u8 *, 0xEF));
            }
        }
    }
    return var_r3;
}
