#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u32 fn_80047C18();           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern volatile f32 lbl_80385B00;
extern const f32 lbl_80387918;
extern f32 lbl_80387934;
extern f32 lbl_8038793C;
extern f32 lbl_80387964;
extern const f32 lbl_80387968;
extern const f32 lbl_8038796C;
extern const f32 lbl_80387990;
extern const f32 lbl_8038799C;
extern volatile f32 lbl_803879A0;
extern f32 lbl_803879A4;

u32 fn_80052A60(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    M2C_UNK sp74;
    f32 temp_f31;
    M2C_UNK sp2C;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 temp_f1_2;
    s16 sp10;
    s16 spE;
    s16 spC;
    f32 sp8;
    f32 temp_f1;
    f32 sp14;
    f32 temp_f1_3;
    f32 temp_f1_4;
    u32 phi_r3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    M2C_UNK sp50;
    f32 temp_f4;
    s16 temp_r3_2;
    s32 temp_r3;
    u16 temp_r3_3;
    u32 temp_r4;
    u32 temp_ret;
    void *temp_r6;
    f32 phi_f3;
    f32 phi_f1;
    f32 phi_f0;
    f32 phi_f1_2;
    f32 phi_f2;
    f32 phi_f1_3;
    f32 phi_f1_4;
    f32 phi_f0_2;
    s16 phi_r0;
    f32 temp_f1_5;

    u8 *sp28;
    u8 *sp24;
    __typeof__(fn_80054C98(arg0, temp_r4, ((s32)0), temp_f30, sp8, phi_f3, ((s32)0), ((s32)0))) __m2c_bw1;
    f32 __m2c_bw2;
    __typeof__(fn_80054840(arg0)) __m2c_bw3;
    __typeof__(fn_80052F80(arg0)) __m2c_bw4;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2AC) == 0) {
        fn_800459F0((void *) arg0);
        M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2AC) + 1);
    }
    temp_f30 = M2C_FIELD(arg0, f32 *, 0x134);
    sp8 = M2C_FIELD(arg0, f32 *, 0x138);
    temp_ret = fn_800456D8(arg0, (u32) &sp8, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r4 = (u32) (u64) temp_ret;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x138);
    temp_f31 = (*( f32 *)(void *)&(temp_ret));
    if (!(temp_f2 < lbl_80387918)) {
        return phi_r3;
    }
        phi_f1 = -temp_f2;
        } else {
        phi_f1 = temp_f2;
        }
        phi_f3 = sp8;
        if (sp8 < lbl_80387918) {
        phi_f3 = -sp8;
        }
        if (phi_f3 < phi_f1) {
        sp8 = temp_f2;
        }
        __m2c_bw1 = (fn_80054C98(arg0, temp_r4, ((s32)0), temp_f30, sp8, phi_f3, ((s32)0), ((s32)0)));
        temp_f4 = lbl_80387964 * (*( f32 *)(void *)&__m2c_bw1) * lbl_80385B00;
        temp_f2_2 = lbl_80387990 * M2C_FIELD(arg0, f32 *, 0x13C) * lbl_80385B00;
        phi_f2 = temp_f2_2;
        if (temp_f4 < lbl_80387918) {
        phi_f1_2 = -temp_f4;
        } else {
        phi_f1_2 = temp_f4;
        }
        if (temp_f2_2 < lbl_80387918) {
        phi_f0 = -temp_f2_2;
        } else {
        phi_f0 = temp_f2_2;
        }
        if (phi_f0 < phi_f1_2) {
        phi_f2 = temp_f4;
        }
        M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) (M2C_FIELD(arg0, f32 *, 0x2E0) + (phi_f2 + temp_f31));
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x13C);
        phi_f1_3 = temp_f1;
        if (temp_f1 < lbl_80387918) {
        phi_f1_3 = -temp_f1;
        }
        ((s32)0);
        if (phi_f1_3 == lbl_80387968) {
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x2E0);
        M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) -((lbl_80387968 * (lbl_80385B00 * temp_f1_2)) - temp_f1_2);
        } else {
        temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x2E0);
        M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) -((lbl_80387968 * (lbl_80385B00 * temp_f1_3)) - temp_f1_3);
        }
        temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x13C);
        phi_f1_4 = temp_f1_4;
        if (temp_f1_4 < lbl_80387918) {
        phi_f1_4 = -temp_f1_4;
        }
        M2C_FIELD(arg0, f32 *, 0x2E4) = phi_f1_4;
        temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x2E4);
        phi_f0_2 = lbl_80387934;
        if (temp_f1_5 > lbl_80387934) {
        } else {
        phi_f0_2 = temp_f1_5;
        }
        M2C_FIELD(arg0, f32 *, 0x2E4) = phi_f0_2;
        __m2c_bw3 = (fn_80054840(arg0));
        __m2c_bw2 = (fn_80054264(arg0, (*( f32 *)(void *)&__m2c_bw3), ((s32)0)));
        fn_80053628(arg0, (*( f32 *)(void *)&__m2c_bw2), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_r6 = M2C_FIELD(arg0, void **, 0x2B0);
        spC = (s16) M2C_FIELD(temp_r6, s32 *, 0x20);
        spE = (s16) M2C_FIELD(temp_r6, s32 *, 0x24);
        sp10 = (s16) M2C_FIELD(temp_r6, s32 *, 0x28);
        fn_8001295C((s32) &sp2C, (s32) &spC, 4);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 1) {
        sp14 = M2C_FIELD(arg0, f32 *, 0x2B4) + M2C_FIELD(arg0, f32 *, 0x364);
        sp18 = M2C_FIELD(arg0, f32 *, 0x2B8) + M2C_FIELD(arg0, f32 *, 0x368);
        sp1C = M2C_FIELD(arg0, f32 *, 0x2BC) + M2C_FIELD(arg0, f32 *, 0x36C);
        fn_800131C4(&sp20, &sp14, &sp2C);
        spC = (s16) (lbl_8038796C * (M2C_FIELD(arg0, f32 *, 0x2D8) - M2C_FIELD(arg0, f32 *, 0x360)));
        } else {
        fn_800131C4(&sp20, arg0 + 0x2B4, &sp2C);
        spC = (s16) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2D8));
        }
        spE = 0x8000 - (s32) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2DC));
        sp10 = (s16) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2E0));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 0) + sp20);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 4) + (u32) sp24);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 8) + (u32) sp28);
        fn_8001295C((s32) &sp50, (s32) &spC, 4);
        fn_80013228(&sp74, &sp50, &sp2C);
        fn_80011F78((u32) &sp74, (u32) &spC, ((s32)0), ((s32)0), ((s32)0));
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) spC;
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) spE;
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) sp10;
        sp14 = M2C_FIELD(arg0, f32 *, 0x2B4);
        sp18 = M2C_FIELD(arg0, f32 *, 0x2B8);
        sp1C = M2C_FIELD(arg0, f32 *, 0x2BC);
        fn_800131C4(&sp20, &sp14, &sp2C);
        M2C_FIELD(arg0, f32 *, 0x348) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 0) + sp20);
        M2C_FIELD(arg0, f32 *, 0x34C) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 4) + (u32) sp24);
        M2C_FIELD(arg0, f32 *, 0x350) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 8) + (u32) sp28);
        sp18 += lbl_8038793C;
        fn_800131C4(&sp20, &sp14, &sp2C);
        M2C_FIELD(arg0, f32 *, 0x338) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 0) + sp20);
        M2C_FIELD(arg0, f32 *, 0x33C) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 4) + (u32) sp24);
        M2C_FIELD(arg0, f32 *, 0x340) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 8) + (u32) sp28);
        __m2c_bw4 = (fn_80052F80(arg0));
        fn_80046ABC(arg0, (*( f32 *)(void *)&__m2c_bw4), ((s32)0), ((s32)0));
        temp_r3 = fn_8001D1C4();
        if (temp_r3 != 0) {
        temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x268);
        phi_r0 = 1;
        if (temp_r3_2 >= 1) {
        *((s32 *) &phi_r0) = temp_r3_2;
        }
        M2C_FIELD(arg0, s16 *, 0x268) = phi_r0;
        goto block_36;
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 0x268) <= 0) {
        fn_8001D100(temp_r3);
        M2C_FIELD(&lbl_802A2B60, u8 *, 0x177) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x177) | 1);
        return fn_80047C18(arg0, 3, &lbl_802A2B60);
        }
        block_36:
        temp_r3_3 = M2C_FIELD(arg0, u16 *, 0x132);
        phi_r3 = (u32) temp_r3_3;
        if (temp_r3_3 & 0x40) {
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x380) == lbl_8038799C) {
        fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x110U, 0U, 0U, 0U, lbl_80387934, lbl_80387918, ((s32)0), ((s32)0));
        return fn_80047C18(arg0, 1);
        }
        }
        if (temp_r3_3 & 0x800) {
        M2C_FIELD(arg0, f32 *, 0x304) = (f32) lbl_803879A0;
        return fn_80047C18(arg0, 2);
        }
        if (temp_r3_3 & 0x1000) {
        M2C_FIELD(arg0, f32 *, 0x304) = (f32) lbl_803879A4;
        phi_r3 = fn_80047C18(arg0, 2);
}
