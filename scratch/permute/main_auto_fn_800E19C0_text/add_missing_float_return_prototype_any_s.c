#include "types.h"

M2C_UNK fn_800D6E48(s32, s32);                      /* extern */
M2C_UNK fn_800E1554(f32 *, f32 *, M2C_UNK *);       /* extern */
extern M2C_UNK fn_800E16E0();
M2C_UNK fn_800E3224(void *, s32 *);                 /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802D2700;
__declspec(section ".data") extern M2C_UNK lbl_802D270C;
__declspec(section ".data") extern s32 lbl_802D2924;
extern f32 lbl_80385B08;
extern void *lbl_803861D8;
extern u8 *lbl_803861DC;
extern void *lbl_803861E0;
extern s32 lbl_803861E4;
extern u8 lbl_803861E8;
extern f32 lbl_803894F0;
extern f32 lbl_803894F4;
extern const f64 lbl_80389518;
extern f32 lbl_80389520;
extern volatile f32 lbl_80389524;
extern const f32 lbl_8038952C;
extern const f32 lbl_80389534;
extern f32 lbl_80389538;
extern f32 lbl_8038953C;
extern const f32 lbl_80389544;
extern f32 lbl_80389548;
extern const f64 lbl_80389550;
extern const f64 lbl_80389558;
extern const f32 lbl_80389560;
extern const f32 lbl_80389564;
extern s32 lbl_8038B6B8;

u32 fn_800E19C0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp3DC;
    f32 sp3D8;
    f32 sp3D4;
    f32 sp3D0;
    f32 sp3CC;
    f32 sp3C8;
    s32 sp3C4;
    s32 sp3C0;
    s32 sp3BC;
    s32 sp3B8;
    s32 sp3B4;
    s32 sp3B0;
    M2C_UNK sp380;
    M2C_UNK sp350;
    s32 sp34C;
    s32 sp348;
    s32 sp344;
    s32 sp340;
    s32 sp33C;
    s32 sp338;
    s32 sp334;
    s32 sp330;
    s32 sp32C;
    s32 sp328;
    s32 sp324;
    s32 sp320;
    s32 sp31C;
    s32 sp318;
    s32 sp314;
    s32 sp310;
    s32 sp30C;
    s32 sp308;
    s32 sp304;
    s32 sp300;
    s32 sp2FC;
    s32 sp2F8;
    s32 sp2F4;
    s32 sp2F0;
    s32 sp2C0;
    s32 sp290;
    f32 sp28C;
    f32 sp288;
    f32 sp284;
    f32 sp280;
    f32 sp27C;
    f32 sp278;
    f32 sp274;
    f32 sp270;
    f32 sp26C;
    f32 sp268;
    f32 sp264;
    f32 sp260;
    f32 sp25C;
    f32 sp258;
    f32 sp254;
    f32 sp250;
    f32 sp24C;
    f32 sp248;
    f32 sp244;
    f32 sp240;
    f32 sp23C;
    f32 sp230;
    f32 sp224;
    M2C_UNK sp218;
    f32 sp20C;
    M2C_UNK sp200;
    f32 sp1F4;
    f32 sp1E8;
    f32 sp1E4;
    f32 sp1E0;
    f32 sp1DC;
    f32 sp1D0;
    f32 sp1C4;
    M2C_UNK sp1B8;
    M2C_UNK sp1AC;
    f32 sp1A0;
    f32 sp194;
    M2C_UNK sp188;
    f32 sp17C;
    f32 sp170;
    M2C_UNK sp164;
    M2C_UNK sp158;
    f32 sp14C;
    f32 sp140;
    M2C_UNK sp134;
    f32 sp128;
    f32 sp11C;
    M2C_UNK sp110;
    M2C_UNK sp104;
    f32 spF8;
    f32 spEC;
    M2C_UNK spE0;
    f32 spD4;
    f32 spC8;
    M2C_UNK spBC;
    M2C_UNK spB0;
    f32 spA4;
    f32 sp98;
    M2C_UNK sp8C;
    f32 sp80;
    f32 sp74;
    f32 sp68;
    f32 sp5C;
    f32 sp50;
    M2C_UNK sp44;
    f32 sp38;
    M2C_UNK sp2C;
    s16 sp28;
    s16 sp26;
    s16 sp24;
    s16 sp20;
    s16 sp1E;
    s16 sp1C;
    s16 sp18;
    s16 sp16;
    s16 sp14;
    s16 sp10;
    s16 spE;
    s16 spC;
    u32 unkspB;
    u32 unkspA;
    u32 unksp9;
    u32 sp1F8;
    u32 sp214;
    u32 sp210;
    u32 sp22C;
    u32 sp228;
    u32 sp238;
    u32 sp234;
    u32 sp1C8;
    u32 sp1D8;
    u32 sp1D4;
    u32 sp1F0;
    u32 sp1EC;
    u32 sp1FC;
    u32 sp124;
    u32 sp120;
    u32 sp148;
    u32 sp144;
    u32 sp178;
    u32 sp174;
    u32 sp19C;
    u32 sp198;
    u32 sp1CC;
    u32 sp7C;
    u32 spA0;
    u32 sp9C;
    u32 spD0;
    u32 spCC;
    u32 spF4;
    u32 sp54;
    u32 sp64;
    u32 sp60;
    u32 sp70;
    u32 sp6C;
    u32 sp78;
    u32 sp2D0;
    u32 sp2CC;
    u32 sp2C8;
    u32 sp2C4;
    u32 sp58;
    u32 sp2EC;
    u32 sp2E8;
    u32 sp2E4;
    u32 sp2E0;
    u32 sp2DC;
    u32 sp2D8;
    u32 sp2D4;
    u32 spF0;
    u32 sp2B4;
    u32 sp2B0;
    u32 sp2AC;
    u32 sp2A8;
    u32 sp2A4;
    u32 sp2A0;
    u32 sp29C;
    u32 sp298;
    u32 sp294;
    u32 sp2BC;
    u32 sp40;
    u32 sp3C;
    u32 sp2B8;
    s32 sp8;                                        /* compiler-managed */
    f32 *var_r30;
    f32 *var_r3_2;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f31_4;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 var_f1;
    f32 var_f29;
    f32 var_f29_2;
    f32 var_f2;
    f32 var_f31;
    f32 var_f3;
    f64 temp_f29;
    f64 var_f0;
    f64 var_f0_2;
    f64 var_f0_3;
    s16 temp_r25_2;
    s16 temp_r30;
    s16 temp_r30_2;
    s16 temp_r3_2;
    s16 var_r0;
    s32 *var_r0_2;
    s32 *var_r29_2;
    s32 temp_cr0_eq;
    s32 temp_r24_2;
    s32 temp_ret;
    s32 var_r24;
    s32 var_r24_2;
    s32 var_r24_5;
    s32 var_r24_6;
    s32 var_r25;
    s32 var_r25_2;
    s32 var_r25_3;
    s32 var_r29;
    s32 var_r31;
    u32 temp_r24_3;
    u32 temp_r24_4;
    u32 temp_r30_3;
    u32 temp_r30_4;
    u32 temp_r3_18;
    u32 temp_r3_3;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r4;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r0_5;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r24_5;
    u8 temp_r24_6;
    u8 temp_r3;
    u8 temp_r4_4;
    u8 var_r0_3;
    u8 var_r0_4;
    u8 var_r3;
    u8 var_r4;
    u8 var_r4_4;
    void *temp_r24;
    void *temp_r25;
    void *temp_r31;
    void *temp_r3_10;
    void *temp_r3_11;
    void *temp_r3_12;
    void *temp_r3_13;
    void *temp_r3_14;
    void *temp_r3_15;
    void *temp_r3_16;
    void *temp_r3_17;
    void *temp_r3_19;
    void *temp_r3_4;
    void *temp_r3_7;
    void *temp_r3_8;
    void *temp_r3_9;
    void *temp_r4_2;
    void *temp_r4_3;
    u8 *var_r24_3;
    u8 *var_r24_4;
    u8 *var_r31_2;
    void *var_r4_2;
    void *var_r4_3;
    void *var_r7;

    var_f1 = farg0;
    temp_f27 = var_f1;
    M2C_FIELD(arg0, f32 *, 0) = farg1;
    M2C_FIELD(arg0, u8 *, 4) = 0xBU;
    M2C_FIELD(arg0, u8 *, 5) = (u8) M2C_FIELD(lbl_803861DC, u8 *, 0x37);
    if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x800) {
        temp_ret = fn_8015F430();
        var_f1 = M2C_BITWISE(f32, temp_ret);
        M2C_FIELD(arg0, s8 *, 6) = temp_ret;
    }
    temp_r0 = M2C_FIELD(lbl_803861DC, u8 *, 0x52);
    if (temp_r0 != 0) {
        temp_r25 = (void *)(arg0 + temp_r0);
        if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x73) == 1) {
            var_f1 = lbl_80389520 * ((lbl_80389524 * (f32) fn_8015F430()) / lbl_80389544);
            var_r0 = (s16) (var_f1 / lbl_80389548);
        } else {
            var_r0 = 0;
        }
        M2C_FIELD(temp_r25, s16 *, 0) = var_r0;
        M2C_FIELD(temp_r25, s16 *, 2) = 0;
        temp_r3_2 = M2C_FIELD(temp_r25, s16 *, 0);
        if ((temp_r3_2 != 0) && ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x73) != 2)) {
            /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_8015F068((u32) temp_r3_2, (u32) lbl_803861E0, var_f1);
            temp_f1 = M2C_BITWISE(f32, temp_ret_2);
            M2C_FIELD(temp_r25, f32 *, 4) = temp_f1;
            M2C_FIELD(temp_r25, f32 *, 8) = M2C_BITWISE(f32, fn_8015EFD0((u32) M2C_FIELD(temp_r25, s16 *, 0), (u32) (u64) temp_ret_2, temp_f1));
        }
    }
    temp_r0_2 = M2C_FIELD(lbl_803861DC, u8 *, 0x53);
    temp_f30 = M2C_FIELD(lbl_803861D8, f32 *, 0xE8);
    if (temp_r0_2 != 0) {
        M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0) = temp_f30;
    }
    var_r29 = 0;
    var_r25 = 0;
    var_r24 = 0;
loop_13:
    if (var_r25 < (s32) M2C_FIELD(lbl_803861DC, u8 *, 0x44)) {
        fn_800D6E48(arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x54) + var_r29), M2C_FIELD(*(lbl_803861DC + (var_r24 + 0x38)), s32 *, 0x10));
        var_r24 += 4;
        var_r25 += 1;
        var_r29 += 8;
        goto loop_13;
    }
    *((s32 *) &sp8) = lbl_8038B6B8;
    sp8 = M2C_FIELD(lbl_803861E0, u8 *, 0xBB);
    unksp9 = M2C_FIELD(lbl_803861E0, u8 *, 0xBE);
    unkspA = M2C_FIELD(lbl_803861E0, u8 *, 0xC1);
    unkspB = M2C_FIELD(lbl_803861E0, u8 *, 0xB8);
    fn_800E344C((u32) &sp8, (u32) (lbl_803861DC + 8));
    var_r24_2 = 0;
loop_16:
    if (var_r24_2 < (s32) (M2C_FIELD(lbl_803861E0, u8 *, 0x70) + 1)) {
        temp_r3_3 = fn_800E1260(arg0, (u32) var_r24_2);
        var_r24_2 += 1;
        M2C_FIELD(temp_r3_3, u8 *, 0) = sp8;
        M2C_FIELD(temp_r3_3, u8 *, 1) = unksp9;
        M2C_FIELD(temp_r3_3, u8 *, 2) = unkspA;
        M2C_FIELD(temp_r3_3, u8 *, 3) = unkspB;
        goto loop_16;
    }
    temp_r3_4 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    var_r4 = M2C_FIELD(temp_r3_4, u8 *, 7);
    temp_r24 = (void *) (arg1 + M2C_FIELD(temp_r3_4, u8 *, 8));
    if (var_r4 != 0) {
        var_r0_2 = (int *) (arg1 + var_r4);
    } else {
        var_r0_2 = NULL;
    }
    var_r29_2 = var_r0_2;
    if (var_r0_2 == NULL) {
        if ((s8) lbl_803861E8 == 0) {
            var_r4 = M2C_BITWISE(u8, M2C_FIELD(&lbl_802D270C, f32 *, 0x28));
            M2C_FIELD(&lbl_802D2924, s32 *, 0) = M2C_FIELD(&lbl_802D270C, s32 *, 0);
            M2C_FIELD(&lbl_802D2924, s32 *, 4) = (s32) M2C_FIELD(&lbl_802D270C, s32 *, 4);
            M2C_FIELD(&lbl_802D2924, s32 *, 8) = (s32) M2C_FIELD(&lbl_802D270C, s32 *, 8);
            M2C_FIELD(&lbl_802D2924, s32 *, 0xC) = (s32) M2C_FIELD(&lbl_802D270C, s32 *, 0xC);
            M2C_FIELD(&lbl_802D2924, s32 *, 0x10) = (s32) M2C_FIELD(&lbl_802D270C, s32 *, 0x10);
            M2C_FIELD(&lbl_802D2924, s32 *, 0x14) = (s32) M2C_FIELD(&lbl_802D270C, s32 *, 0x14);
            M2C_FIELD(&lbl_802D2924, f32 *, 0x18) = (f32) M2C_FIELD(&lbl_802D270C, f32 *, 0x18);
            M2C_FIELD(&lbl_802D2924, f32 *, 0x1C) = (f32) M2C_FIELD(&lbl_802D270C, f32 *, 0x1C);
            M2C_FIELD(&lbl_802D2924, f32 *, 0x20) = (f32) M2C_FIELD(&lbl_802D270C, f32 *, 0x20);
            M2C_FIELD(&lbl_802D2924, f32 *, 0x24) = (f32) M2C_FIELD(&lbl_802D270C, f32 *, 0x24);
            M2C_FIELD(&lbl_802D2924, f32 *, 0x28) = M2C_BITWISE(f32, var_r4);
            M2C_FIELD(&lbl_802D2924, f32 *, 0x2C) = (f32) M2C_FIELD(&lbl_802D270C, f32 *, 0x2C);
            lbl_803861E8 = 1;
        }
        var_r29_2 = &lbl_802D2924;
        M2C_FIELD(&lbl_802D2924, f32 *, 0x24) = (f32) M2C_FIELD(temp_r24, f32 *, 0);
        M2C_FIELD(&lbl_802D2924, f32 *, 0x28) = (f32) M2C_FIELD(temp_r24, f32 *, 4);
        M2C_FIELD(&lbl_802D2924, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r24, f32 *, 8);
    }
    var_f2 = M2C_FIELD(lbl_803861E0, f32 *, 0x34);
    var_f31 = temp_f30 * ((temp_f27 * (M2C_FIELD(lbl_803861E0, f32 *, 0x38) - var_f2)) + var_f2);
    if (var_f31 != lbl_803894F0) {
        if ((var_f31 < lbl_803894F0) != 0) {
            temp_f2 = lbl_803894F0 + ((lbl_803894F4 * (f32) fn_801F9500()) / lbl_80389544);
            var_f31 = -var_f31 * -((temp_f2 * (temp_f2 * temp_f2)) - lbl_803894F4);
        }
        temp_f29 = (f64) (fn_8015F430() - 0x3FFF);
        if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x4000) {
            temp_r3_5 = fn_8015F430();
            var_r31 = (s32) ((temp_r3_5 >> 0x1FU) + temp_r3_5) >> 1;
        } else {
            var_r31 = fn_8015F430() - 0x3FFF;
        }
        var_r4 = 0x43300000;
        temp_f2_2 = (f32) (f64) (fn_8015F430() - 0x3FFF);
        sp28C = (f32) temp_f29;
        sp284 = temp_f2_2;
        sp288 = (f32) (f64) var_r31;
        temp_r0_3 = M2C_FIELD(lbl_803861E0, u8 *, 9);
        switch ((s32) temp_r0_3) {                  /* irregular */
        case 1:
            sp28C = lbl_803894F0;
            break;
        case 2:
            sp284 = lbl_803894F0;
            break;
        case 3:
            sp288 = lbl_803894F0;
            break;
        }
        var_f3 = lbl_803894F0;
        temp_f1_2 = (sp28C * sp28C) + ((sp284 * sp284) + (sp288 * sp288));
        if (temp_f1_2 != var_f3) {
            if (var_f3 == temp_f1_2) {
                var_f0 = lbl_80389518;
            } else {
                var_f0 = (f64) temp_f1_2 * __frsqrte(temp_f1_2);
            }
            var_f3 = (f32) var_f0;
        }
        temp_f3 = var_f31 / var_f3;
        var_f2 = (f32) ((f64) sp284 * (f64) temp_f3);
        sp284 = var_f2;
        sp288 = (f32) ((f64) sp288 * (f64) temp_f3);
        sp28C = (f32) ((f64) sp28C * (f64) temp_f3);
    } else {
        sp284 = lbl_803894F0;
        sp288 = lbl_803894F0;
        sp28C = lbl_803894F0;
    }
    if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x1000) {
        temp_f31 = lbl_80389560 * temp_f30 * lbl_8038952C;
        temp_f29_2 = (f32) ((f64) temp_f30 * (lbl_80389550 * __frsqrte(lbl_80389550)) * lbl_80389558);
        temp_ret_3 = fn_801FF69C((u32) lbl_803861E0, (u32) var_r4, ((s32)0), ((s32)0), ((s32)0), sp288 / temp_f31);
        temp_r3_6 = temp_ret_3;
        temp_r4 = (u32) (u64) temp_ret_3;
        temp_r24_2 = (s32) (f32) M2C_BITWISE(f64, temp_ret_3);
        if (temp_r24_2 & 1) {
            var_f2 = temp_f29_2 * (lbl_8038952C + (f32) M2C_BITWISE(f64, fn_801FF69C(temp_r3_6, temp_r4, ((s32)0), ((s32)0), ((s32)0), sp284 / temp_f29_2)));
        } else {
            var_f2 = temp_f29_2 * (f32) M2C_BITWISE(f64, fn_801FF69C(temp_r3_6, temp_r4, ((s32)0), ((s32)0), ((s32)0), sp284 / temp_f29_2));
        }
        sp284 = var_f2;
        sp288 = (f32) temp_r24_2 * temp_f31;
    }
    fn_800E33E0(temp_f27, var_f2, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    sp278 = sp230;
    sp27C = sp234;
    *((s32 *) &sp280) = sp238;
    temp_f1_3 = M2C_FIELD(lbl_803861E0, f32 *, 0x2C);
    temp_f31_2 = (temp_f27 * (M2C_FIELD(lbl_803861E0, f32 *, 0x30) - temp_f1_3)) + temp_f1_3;
    var_f29 = temp_f31_2;
    if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x2000) {
        temp_f5 = (f32) ((f64) sp278 * (f64) temp_f30);
        temp_f4 = (f32) ((f64) sp27C * (f64) temp_f30);
        sp278 = temp_f5;
        temp_f3_2 = (f32) ((f64) sp280 * (f64) temp_f30);
        sp27C = temp_f4;
        sp280 = temp_f3_2;
        sp284 -= temp_f5;
        sp288 -= temp_f4;
        sp28C -= temp_f3_2;
        fn_800E3384(&sp218, &sp284);
        fn_800E1588(temp_f31_2 * temp_f30);
        sp284 = sp224;
        var_f29 = lbl_803894F0;
        sp288 = sp228;
        sp28C = sp22C;
        sp284 = sp224 + sp278;
        sp288 = sp228 + sp27C;
        sp28C = sp22C + sp280;
    }
    fn_800E33E0(temp_f27, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800E1588(temp_f30);
    temp_f4_2 = sp284 + sp20C;
    temp_f1_4 = sp28C;
    temp_f2_3 = sp288 + sp210;
    sp284 = temp_f4_2;
    temp_f0 = temp_f1_4 + sp214;
    sp288 = temp_f2_3;
    sp28C = temp_f0;
    if (M2C_FIELD(lbl_803861D8, u16 *, 0x44) & 0x800) {
        sp26C = temp_f4_2;
        sp270 = temp_f2_3;
        sp274 = temp_f0;
    } else {
        fn_800E3300(temp_f1_4, temp_f2_3);
        sp26C = sp1F4;
        sp270 = sp1F8;
        sp274 = sp1FC;
        sp26C = sp1F4 + M2C_FIELD(arg2, f32 *, 0);
        sp270 = sp1F8 + M2C_FIELD(arg2, f32 *, 4);
        sp274 = sp1FC + M2C_FIELD(arg2, f32 *, 8);
    }
    if (lbl_803894F0 == var_f29) {
        sp3B0 = M2C_FIELD(&lbl_802D270C, s32 *, 0);
        sp3B4 = M2C_FIELD(&lbl_802D270C, s32 *, 4);
        sp3B8 = M2C_FIELD(&lbl_802D270C, s32 *, 8);
        sp3BC = M2C_FIELD(&lbl_802D270C, s32 *, 0xC);
        sp3C0 = M2C_FIELD(&lbl_802D270C, s32 *, 0x10);
        sp3C4 = M2C_FIELD(&lbl_802D270C, s32 *, 0x14);
        sp3C8 = M2C_FIELD(&lbl_802D270C, f32 *, 0x18);
        sp3CC = M2C_FIELD(&lbl_802D270C, f32 *, 0x1C);
        sp3D0 = M2C_FIELD(&lbl_802D270C, f32 *, 0x20);
        sp3D4 = M2C_FIELD(&lbl_802D270C, f32 *, 0x24);
        sp3D8 = M2C_FIELD(&lbl_802D270C, f32 *, 0x28);
        sp3DC = M2C_FIELD(&lbl_802D270C, f32 *, 0x2C);
    } else if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 9) == 4) {
        temp_f3_3 = lbl_80389524 * (f32) fn_8015F430();
        sp24 = 0;
        sp28 = (s16) ((lbl_80389520 * (temp_f3_3 / lbl_80389544)) / lbl_80389524);
        sp26 = (s16) ((lbl_80389520 * (var_f29 * lbl_8038952C)) / lbl_80389524);
        fn_800139B8((u32) &sp3B0, (u32) &sp24, 0U, 0U);
    } else {
        temp_f31_3 = var_f29 * lbl_8038952C;
        temp_r25_2 = (s16) ((lbl_80389520 * (((var_f29 * (f32) fn_8015F430()) / lbl_80389544) - temp_f31_3)) / lbl_80389524);
        temp_f3_4 = (f32) fn_8015F430();
        sp20 = 0;
        sp1E = temp_r25_2;
        sp1C = (s16) ((lbl_80389520 * (((var_f29 * temp_f3_4) / lbl_80389544) - temp_f31_3)) / lbl_80389524);
        fn_800139B8((u32) &sp3B0, (u32) &sp1C, 4U, 0U);
        fn_800E32A0((u32) &sp3B0, (u32) M2C_FIELD(lbl_803861E0, u8 *, 9));
    }
    if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x2000) {
        fn_800E16E0(&sp1E8, &sp284, &sp278);
        sp278 = sp1E8;
        sp27C = sp1EC;
        sp280 = sp1F0;
    } else {
        var_r0_3 = 0;
        if ((sp278 == M2C_FIELD(&lbl_802D2700, f32 *, 0)) && (sp27C == M2C_FIELD(&lbl_802D2700, f32 *, 4)) && (sp280 == M2C_FIELD(&lbl_802D2700, f32 *, 8))) {
            var_r0_3 = 1;
        }
        if (var_r0_3 != 0) {
            var_r0_4 = 0;
            if ((sp284 != M2C_FIELD(&lbl_802D2700, f32 *, 0)) || (sp288 != M2C_FIELD(&lbl_802D2700, f32 *, 4)) || (sp28C != M2C_FIELD(&lbl_802D2700, f32 *, 8))) {
                var_r0_4 = 1;
            }
            if (var_r0_4 != 0) {
                var_r3_2 = &sp284;
            } else {
                var_r3_2 = &sp1DC;
                sp1DC = lbl_803894F0;
                sp1E0 = lbl_803894F0;
                sp1E4 = lbl_803894F4;
            }
            sp278 = M2C_FIELD(var_r3_2, f32 *, 0);
            sp27C = M2C_FIELD(var_r3_2, f32 *, 4);
            sp280 = M2C_FIELD(var_r3_2, f32 *, 8);
        }
    }
    temp_r30 = fn_8015F1BC(sp278, sp280, ((s32)0));
    temp_f1_5 = (sp278 * sp278) + (sp280 * sp280);
    if (lbl_803894F0 == temp_f1_5) {
        var_f0_2 = lbl_80389518;
    } else {
        var_f0_2 = (f64) temp_f1_5 * __frsqrte(temp_f1_5);
    }
    sp14 = -fn_8015F1BC(sp27C, (f32) var_f0_2, ((s32)0));
    sp16 = temp_r30;
    sp18 = 0;
    fn_800134B4(M2C_BITWISE(f32, fn_800139B8((u32) &sp380, (u32) &sp14, 4U, 0U)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if (((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x85) != 0) && (temp_cr0_eq = (u8) M2C_FIELD(lbl_803861DC, u8 *, 0x47) == 0, (temp_cr0_eq != 0))) {
        if (temp_cr0_eq == 0) {
            var_r31_2 = M2C_FIELD(lbl_803861DC, void **, 0x4C);
        } else {
            var_r31_2 = (unsigned char *) (lbl_803861E4 + 0xCC);
        }
        var_r24_3 = var_r31_2;
        var_r25_2 = 0;
        M2C_FIELD(var_r31_2, f32 *, 0) = (f32) lbl_803894F0;
        M2C_FIELD(var_r31_2, f32 *, 4) = (f32) lbl_803894F0;
        M2C_FIELD(var_r31_2, f32 *, 8) = (f32) lbl_803894F0;
        M2C_FIELD(var_r31_2, f32 *, 0xC) = (f32) M2C_FIELD(lbl_803861E0, f32 *, 0xC4);
        M2C_FIELD(var_r31_2, f32 *, 0x10) = (f32) M2C_FIELD(lbl_803861E0, f32 *, 0xC8);
        M2C_FIELD(var_r31_2, f32 *, 0x14) = (f32) M2C_FIELD(lbl_803861E0, f32 *, 0xCC);
        M2C_FIELD(var_r31_2, f32 *, 0x18) = (f32) M2C_FIELD(lbl_803861E0, f32 *, 0xD0);
        M2C_FIELD(var_r31_2, f32 *, 0x1C) = (f32) M2C_FIELD(lbl_803861E0, f32 *, 0xD4);
        M2C_FIELD(var_r31_2, f32 *, 0x20) = (f32) M2C_FIELD(lbl_803861E0, f32 *, 0xD8);
        M2C_FIELD(var_r31_2, f32 *, 0x24) = (f32) M2C_FIELD(lbl_803861E0, f32 *, 0xDC);
        M2C_FIELD(var_r31_2, f32 *, 0x28) = (f32) M2C_FIELD(lbl_803861E0, f32 *, 0xE0);
        M2C_FIELD(var_r31_2, f32 *, 0x2C) = (f32) M2C_FIELD(lbl_803861E0, f32 *, 0xE4);
        do {
            M2C_FIELD(var_r24_3, f32 *, 0) = (f32) ((f64) M2C_FIELD(var_r24_3, f32 *, 0) * (f64) temp_f30);
            M2C_FIELD(var_r24_3, f32 *, 4) = (f32) ((f64) M2C_FIELD(var_r24_3, f32 *, 4) * (f64) temp_f30);
            M2C_FIELD(var_r24_3, f32 *, 8) = (f32) ((f64) M2C_FIELD(var_r24_3, f32 *, 8) * (f64) temp_f30);
            fn_800E3224(var_r24_3, &sp3B0);
            var_r25_2 += 1;
            M2C_FIELD(var_r24_3, f32 *, 0) = (f32) (M2C_FIELD(var_r24_3, f32 *, 0) + sp284);
            M2C_FIELD(var_r24_3, f32 *, 4) = (f32) (M2C_FIELD(var_r24_3, f32 *, 4) + sp288);
            M2C_FIELD(var_r24_3, f32 *, 8) = (f32) (M2C_FIELD(var_r24_3, f32 *, 8) + sp28C);
            var_r24_3 += 0xC;
        } while (var_r25_2 < 4);
        if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x77) == 0) {
            var_r25_3 = 0;
            var_r24_4 = var_r31_2;
            do {
                fn_800E3224(var_r24_4, var_r29_2);
                var_r25_3 += 1;
                var_r24_4 += 0xC;
            } while (var_r25_3 < 4);
        }
        if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x85) == 2) {
            fn_800E1588(temp_f30);
            M2C_FIELD(var_r31_2, f32 *, 0x24) = sp1D0;
            M2C_FIELD(var_r31_2, f32 *, 0x28) = sp1D4;
            M2C_FIELD(var_r31_2, f32 *, 0x2C) = sp1D8;
            if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x77) != 0) {
                fn_800E16E0(&sp1A0, (float *) var_r31_2 + 0x24, &sp284);
                fn_800E1588(lbl_803894F4);
                fn_800E152C(lbl_8038953C);
                fn_800E1554(&sp1C4, &sp284, &sp1B8);
                sp260 = sp1C4;
                sp264 = sp1C8;
                sp268 = sp1CC;
                fn_800E16E0(&sp17C, &sp260, var_r31_2 + 0xC, sp1C8, sp1C4);
                fn_800E1588(lbl_803894F4);
                fn_800E152C(lbl_8038953C);
                M2C_FIELD(var_r31_2, f32 *, 0xC) = (f32) (M2C_FIELD(var_r31_2, f32 *, 0xC) + sp194);
                M2C_FIELD(var_r31_2, f32 *, 0x10) = (f32) (M2C_FIELD(var_r31_2, f32 *, 0x10) + sp198);
                temp_f1_6 = M2C_FIELD(var_r31_2, f32 *, 0x14);
                M2C_FIELD(var_r31_2, f32 *, 0x14) = (f32) (temp_f1_6 + sp19C);
                fn_800E16E0(&sp14C, var_r31_2 + 0x24, &sp284, temp_f1_6);
                fn_800E1588(lbl_80389534);
                fn_800E152C(lbl_8038953C);
                fn_800E1554(&sp170, &sp284, &sp164);
                sp260 = sp170;
                sp264 = sp174;
                sp268 = sp178;
                fn_800E16E0(&sp128, &sp260, var_r31_2 + 0x18, sp174, sp170);
                fn_800E1588(lbl_80389534);
                fn_800E152C(lbl_8038953C);
                M2C_FIELD(var_r31_2, f32 *, 0x18) = (f32) (M2C_FIELD(var_r31_2, f32 *, 0x18) + sp140);
                M2C_FIELD(var_r31_2, f32 *, 0x1C) = (f32) (M2C_FIELD(var_r31_2, f32 *, 0x1C) + sp144);
                M2C_FIELD(var_r31_2, f32 *, 0x20) = (f32) (M2C_FIELD(var_r31_2, f32 *, 0x20) + sp148);
            } else {
                fn_800E3224(var_r31_2 + 0x24, var_r29_2);
                fn_800E16E0(&spF8, var_r31_2 + 0x24, &sp26C);
                fn_800E1588(lbl_803894F4);
                fn_800E152C(lbl_8038953C);
                fn_800E1554(&sp11C, &sp26C, &sp110);
                sp254 = sp11C;
                sp258 = sp120;
                sp25C = sp124;
                fn_800E16E0(&spD4, &sp254, var_r31_2 + 0xC, sp120, sp11C);
                fn_800E1588(lbl_803894F4);
                fn_800E152C(lbl_8038953C);
                M2C_FIELD(var_r31_2, f32 *, 0xC) = (f32) (M2C_FIELD(var_r31_2, f32 *, 0xC) + spEC);
                M2C_FIELD(var_r31_2, f32 *, 0x10) = (f32) (M2C_FIELD(var_r31_2, f32 *, 0x10) + spF0);
                temp_f1_7 = M2C_FIELD(var_r31_2, f32 *, 0x14);
                M2C_FIELD(var_r31_2, f32 *, 0x14) = (f32) (temp_f1_7 + spF4);
                fn_800E16E0(&spA4, var_r31_2 + 0x24, &sp26C, temp_f1_7);
                fn_800E1588(lbl_80389534);
                fn_800E152C(lbl_8038953C);
                fn_800E1554(&spC8, &sp26C, &spBC);
                sp254 = spC8;
                sp258 = spCC;
                sp25C = spD0;
                fn_800E16E0(&sp80, &sp254, var_r31_2 + 0x18, spCC, spC8);
                fn_800E1588(lbl_80389534);
                fn_800E152C(lbl_8038953C);
                M2C_FIELD(var_r31_2, f32 *, 0x18) = (f32) (M2C_FIELD(var_r31_2, f32 *, 0x18) + sp98);
                M2C_FIELD(var_r31_2, f32 *, 0x1C) = (f32) (M2C_FIELD(var_r31_2, f32 *, 0x1C) + sp9C);
                M2C_FIELD(var_r31_2, f32 *, 0x20) = (f32) (M2C_FIELD(var_r31_2, f32 *, 0x20) + spA0);
            }
        }
        temp_r0_4 = M2C_FIELD(lbl_803861DC, u8 *, 0x50);
        if (temp_r0_4 != 0) {
            temp_r4_2 = (void *) (arg0 + temp_r0_4);
            M2C_FIELD(temp_r4_2, f32 *, 0) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 0);
            M2C_FIELD(temp_r4_2, f32 *, 4) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 4);
            M2C_FIELD(temp_r4_2, f32 *, 8) = (f32) M2C_FIELD(&lbl_802D2700, f32 *, 8);
        }
    } else {
        temp_r0_5 = M2C_FIELD(lbl_803861DC, u8 *, 0x50);
        if (temp_r0_5 != 0) {
            temp_r3_7 = (void *) (arg0 + temp_r0_5);
            M2C_FIELD(temp_r3_7, f32 *, 0) = sp3C8;
            M2C_FIELD(temp_r3_7, f32 *, 4) = sp3CC;
            M2C_FIELD(temp_r3_7, f32 *, 8) = sp3D0;
            if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x400) {
                fn_800E1588(lbl_80389564);
                sp250 = sp7C;
                sp248 = sp74;
                sp24C = sp78;
                temp_r30_2 = fn_8015F1BC(sp248, sp250, ((s32)0));
                temp_f1_8 = (sp248 * sp248) + (sp250 * sp250);
                if (lbl_803894F0 == temp_f1_8) {
                    var_f0_3 = lbl_80389518;
                } else {
                    var_f0_3 = (f64) temp_f1_8 * __frsqrte(temp_f1_8);
                }
                spC = -fn_8015F1BC(sp24C, (f32) var_f0_3, ((s32)0));
                spE = temp_r30_2;
                sp10 = 0;
                fn_800E3300(M2C_BITWISE(f32, fn_800139B8((u32) &sp350, (u32) &spC, 4U, 0U)), ((s32)0));
                temp_r3_8 = (void *) (arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x50));
                M2C_FIELD(temp_r3_8, f32 *, 0) = sp68;
                M2C_FIELD(temp_r3_8, f32 *, 4) = sp6C;
                M2C_FIELD(temp_r3_8, f32 *, 8) = sp70;
            } else if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x77) == 0) {
                fn_800E3300(sp3CC, sp3D0);
                temp_r3_9 = (void *) (arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x50));
                M2C_FIELD(temp_r3_9, f32 *, 0) = sp5C;
                M2C_FIELD(temp_r3_9, f32 *, 4) = sp60;
                M2C_FIELD(temp_r3_9, f32 *, 8) = sp64;
            }
            temp_f2_4 = M2C_FIELD(lbl_803861E0, f32 *, 0x54);
            var_f29_2 = temp_f30 * ((temp_f27 * (M2C_FIELD(lbl_803861E0, f32 *, 0x58) - temp_f2_4)) + temp_f2_4);
            if ((lbl_803894F0 == var_f29_2) && ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x72) == 4)) {
                var_f29_2 = lbl_80389538;
            }
            fn_800E3384(&sp44, arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x50));
            fn_800E1588(var_f29_2);
            temp_r3_10 = (void *) (arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x50));
            M2C_FIELD(temp_r3_10, f32 *, 0) = sp50;
            M2C_FIELD(temp_r3_10, f32 *, 4) = sp54;
            M2C_FIELD(temp_r3_10, f32 *, 8) = sp58;
            if ((u8) M2C_FIELD(lbl_803861DC, u8 *, 0x51) != 0) {
                fn_801FFD40((s32) lbl_803861D8, (s32) lbl_803861E0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                M2C_FIELD(arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x51), M2C_UNK *, 0) = (f32) ((s32)0);
            }
        }
    }
    if ((u8) M2C_FIELD(lbl_803861DC, u8 *, 0x44) == 0) {
        if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x77) == 0) {
            temp_r24_3 = arg0 + 8;
            fn_800D7080(temp_r24_3, 0U, 0U, ((s32)0), ((s32)0));
            temp_r3_11 = (void *) (temp_r24_3 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 8));
            M2C_FIELD(temp_r3_11, f32 *, 0) = sp26C;
            M2C_FIELD(temp_r3_11, f32 *, 4) = sp270;
            M2C_FIELD(temp_r3_11, f32 *, 8) = sp274;
        } else {
            temp_r24_4 = arg0 + 8;
            fn_800D7080(temp_r24_4, 1U, arg1, ((s32)0), ((s32)0));
            temp_r3_12 = (void *) (temp_r24_4 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 0xA));
            M2C_FIELD(temp_r3_12, f32 *, 0) = sp284;
            M2C_FIELD(temp_r3_12, f32 *, 4) = sp288;
            M2C_FIELD(temp_r3_12, f32 *, 8) = sp28C;
            temp_r3_13 = (void *) (temp_r24_4 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 8));
            M2C_FIELD(temp_r3_13, f32 *, 0) = sp26C;
            M2C_FIELD(temp_r3_13, f32 *, 4) = sp270;
            M2C_FIELD(temp_r3_13, f32 *, 8) = sp274;
        }
    } else if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x77) == 0) {
        temp_r30_3 = arg0 + 8;
        fn_800134B4(M2C_BITWISE(f32, fn_800D7080(temp_r30_3, 2U, 0U, ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_r24_5 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 7);
        sp320 = sp2C0;
        sp324 = sp2C4;
        sp328 = sp2C8;
        sp32C = sp2CC;
        sp330 = sp2D0;
        sp334 = sp2D4;
        sp338 = sp2D8;
        sp33C = sp2DC;
        sp340 = sp2E0;
        sp344 = sp2E4;
        sp348 = sp2E8;
        sp34C = sp2EC;
        if (temp_r24_5 != 0) {
            var_r4_2 = (void *) (temp_r30_3 + temp_r24_5);
        } else {
            var_r4_2 = NULL;
        }
        M2C_FIELD(var_r4_2, s32 *, 0) = sp320;
        M2C_FIELD(var_r4_2, s32 *, 4) = sp324;
        M2C_FIELD(var_r4_2, s32 *, 8) = sp328;
        M2C_FIELD(var_r4_2, s32 *, 0xC) = sp32C;
        M2C_FIELD(var_r4_2, s32 *, 0x10) = sp330;
        M2C_FIELD(var_r4_2, s32 *, 0x14) = sp334;
        M2C_FIELD(var_r4_2, s32 *, 0x18) = sp338;
        M2C_FIELD(var_r4_2, s32 *, 0x1C) = sp33C;
        M2C_FIELD(var_r4_2, s32 *, 0x20) = sp340;
        M2C_FIELD(var_r4_2, s32 *, 0x24) = sp344;
        M2C_FIELD(var_r4_2, s32 *, 0x28) = sp348;
        M2C_FIELD(var_r4_2, s32 *, 0x2C) = sp34C;
        temp_r3_14 = (void *) (temp_r30_3 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 8));
        M2C_FIELD(temp_r3_14, f32 *, 0) = sp26C;
        M2C_FIELD(temp_r3_14, f32 *, 4) = sp270;
        M2C_FIELD(temp_r3_14, f32 *, 8) = sp274;
    } else {
        temp_r30_4 = arg0 + 8;
        temp_f1_9 = M2C_BITWISE(f32, fn_800D7080(temp_r30_4, 3U, arg1, ((s32)0), ((s32)0)));
        temp_r0_6 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 9);
        if (temp_r0_6 != 0) {
            var_r7 = (void *) (temp_r30_4 + temp_r0_6);
        } else {
            var_r7 = NULL;
        }
        M2C_FIELD(var_r7, s32 *, 0) = sp3B0;
        M2C_FIELD(var_r7, s32 *, 4) = sp3B4;
        M2C_FIELD(var_r7, s32 *, 8) = sp3B8;
        M2C_FIELD(var_r7, s32 *, 0xC) = sp3BC;
        M2C_FIELD(var_r7, s32 *, 0x10) = sp3C0;
        M2C_FIELD(var_r7, s32 *, 0x14) = sp3C4;
        M2C_FIELD(var_r7, f32 *, 0x18) = sp3C8;
        M2C_FIELD(var_r7, f32 *, 0x1C) = sp3CC;
        M2C_FIELD(var_r7, f32 *, 0x20) = sp3D0;
        M2C_FIELD(var_r7, f32 *, 0x24) = sp3D4;
        M2C_FIELD(var_r7, f32 *, 0x28) = sp3D8;
        M2C_FIELD(var_r7, f32 *, 0x2C) = sp3DC;
        fn_800134B4(temp_f1_9, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_r24_6 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 7);
        sp2F0 = sp290;
        sp2F4 = sp294;
        sp2F8 = sp298;
        sp2FC = sp29C;
        sp300 = sp2A0;
        sp304 = sp2A4;
        sp308 = sp2A8;
        sp30C = sp2AC;
        sp310 = sp2B0;
        sp314 = sp2B4;
        sp318 = sp2B8;
        sp31C = sp2BC;
        if (temp_r24_6 != 0) {
            var_r4_3 = (void *) (temp_r30_4 + temp_r24_6);
        } else {
            var_r4_3 = NULL;
        }
        M2C_FIELD(var_r4_3, s32 *, 0) = sp2F0;
        M2C_FIELD(var_r4_3, s32 *, 4) = sp2F4;
        M2C_FIELD(var_r4_3, s32 *, 8) = sp2F8;
        M2C_FIELD(var_r4_3, s32 *, 0xC) = sp2FC;
        M2C_FIELD(var_r4_3, s32 *, 0x10) = sp300;
        M2C_FIELD(var_r4_3, s32 *, 0x14) = sp304;
        M2C_FIELD(var_r4_3, s32 *, 0x18) = sp308;
        M2C_FIELD(var_r4_3, s32 *, 0x1C) = sp30C;
        M2C_FIELD(var_r4_3, s32 *, 0x20) = sp310;
        M2C_FIELD(var_r4_3, s32 *, 0x24) = sp314;
        M2C_FIELD(var_r4_3, s32 *, 0x28) = sp318;
        M2C_FIELD(var_r4_3, s32 *, 0x2C) = sp31C;
        temp_r3_15 = (void *) (temp_r30_4 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 0xA));
        M2C_FIELD(temp_r3_15, f32 *, 0) = sp284;
        M2C_FIELD(temp_r3_15, f32 *, 4) = sp288;
        M2C_FIELD(temp_r3_15, f32 *, 8) = sp28C;
        temp_r3_16 = (void *) (temp_r30_4 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 8));
        M2C_FIELD(temp_r3_16, f32 *, 0) = sp26C;
        M2C_FIELD(temp_r3_16, f32 *, 4) = sp270;
        M2C_FIELD(temp_r3_16, f32 *, 8) = sp274;
    }
    if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x71) == 4) {
        var_r3 = 0;
        if (((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x70) != 0) && (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0)) {
            var_r3 = 1;
        }
        if (var_r3 != 0) {
            temp_f27_2 = lbl_803894F0;
            var_r24_5 = 0;
            temp_r4_3 = (void *) (arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x55));
            M2C_FIELD(temp_r4_3, f32 *, 0) = temp_f27_2;
            M2C_FIELD(temp_r4_3, f32 *, 4) = temp_f27_2;
            M2C_FIELD(temp_r4_3, s8 *, 8) = 0;
            M2C_FIELD(temp_r4_3, s8 *, 9) = 0;
            M2C_FIELD(temp_r4_3, u8 *, 0xA) = (u8) M2C_FIELD(lbl_803861E0, u8 *, 0x70);
            M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) | 4);
loop_131:
            temp_r3 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
            if (var_r24_5 < (s32) (temp_r3 + 1)) {
                temp_r3_17 = (void *) (fn_800E1470(arg0, (u32) var_r24_5));
                M2C_FIELD(temp_r3_17, f32 *, 0) = temp_f27_2;
                var_r24_5 += 1;
                M2C_FIELD(temp_r3_17, f32 *, 4) = temp_f27_2;
                M2C_FIELD(temp_r3_17, f32 *, 8) = temp_f27_2;
                goto loop_131;
            }
            return (u32) temp_r3;
        }
        /* Duplicate return node #153. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    var_r3 = 0;
    if (((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x70) != 0) && (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0)) {
        var_r3 = 1;
    }
    if (var_r3 != 0) {
        var_r4_4 = 0;
        temp_r31 = (void *) (arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x55));
        M2C_FIELD(temp_r31, f32 *, 0) = (f32) lbl_803894F0;
        M2C_FIELD(temp_r31, f32 *, 4) = (f32) lbl_803894F0;
        M2C_FIELD(temp_r31, s8 *, 8) = 0;
        M2C_FIELD(temp_r31, u8 *, 9) = 0U;
        M2C_FIELD(temp_r31, u8 *, 0xA) = (u8) M2C_FIELD(lbl_803861E0, u8 *, 0x70);
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) | 4);
        if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x77) == 2) {
            temp_r0_7 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 4);
            if (temp_r0_7 != 0) {
                var_r0_5 = M2C_FIELD(arg0 + 8 + temp_r0_7, M2C_UNK *, 0);
            } else {
                var_r0_5 = 0U;
            }
            if (var_r0_5 != 0U) {
                var_r4_4 = 1;
            }
        }
        var_r30 = &sp26C;
        if (var_r4_4 != 0) {
            var_r30 = &sp284;
        }
        var_r24_6 = 0;
loop_147:
        temp_r4_4 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
        if (var_r24_6 < (s32) (temp_r4_4 + 1)) {
            temp_r3_18 = fn_800E1470(arg0, (u32) var_r24_6);
            var_r24_6 += 1;
            M2C_FIELD(temp_r3_18, f32 *, 0) = (f32) M2C_FIELD(var_r30, f32 *, 0);
            M2C_FIELD(temp_r3_18, f32 *, 4) = (f32) M2C_FIELD(var_r30, f32 *, 4);
            M2C_FIELD(temp_r3_18, f32 *, 8) = (f32) M2C_FIELD(var_r30, f32 *, 8);
            goto loop_147;
        }
        var_r3 = (u8) lbl_803861DC;
        if (M2C_FIELD(var_r3, s32 *, 0x1C) & 0x40000) {
            var_r3 = (u8) M2C_FIELD(arg3, s32 *, 4);
            sp23C = M2C_FIELD(arg3, f32 *, 0);
            temp_f31_4 = M2C_FIELD(lbl_803861E0, f32 *, 0x6C) / (f32) temp_r4_4;
            sp240 = M2C_BITWISE(f32, var_r3);
            sp244 = M2C_FIELD(arg3, f32 *, 8);
            temp_f3_5 = temp_f31_4 / lbl_80385B08;
            sp23C = (f32) ((f64) sp23C * (f64) temp_f3_5);
            sp240 = (f32) ((f64) sp240 * (f64) temp_f3_5);
            sp244 = (f32) ((f64) sp244 * (f64) temp_f3_5);
loop_151:
            if ((u8) M2C_FIELD(temp_r31, u8 *, 0xA) != 0) {
                fn_800E1588((f32) (M2C_FIELD(temp_r31, u8 *, 9) + 1));
                fn_800E1554(&sp38, var_r30, &sp2C);
                temp_r3_19 = (void *) (fn_800E1470(arg0, (u32) M2C_FIELD(temp_r31, u8 *, 9)));
                M2C_FIELD(temp_r3_19, f32 *, 0) = sp38;
                M2C_FIELD(temp_r3_19, f32 *, 4) = sp3C;
                M2C_FIELD(temp_r3_19, f32 *, 8) = sp40;
                M2C_FIELD(temp_r31, u8 *, 0xA) = (u8) (M2C_FIELD(temp_r31, u8 *, 0xA) - 1);
                var_r3 = M2C_FIELD(temp_r31, u8 *, 9);
                M2C_FIELD(temp_r31, u8 *, 9) = (u8) (var_r3 + 1);
                goto loop_151;
            }
            M2C_FIELD(temp_r31, f32 *, 0) = (f32) ((temp_f31_4 - farg1) / temp_f31_4);
        }
    }
    return (u32) var_r3;
}
