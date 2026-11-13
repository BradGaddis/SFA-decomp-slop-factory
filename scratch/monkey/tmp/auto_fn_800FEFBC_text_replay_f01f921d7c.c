#include "types.h"

M2C_UNK fn_800FAF2C(void *, void *, f32 *, f32 *);  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8025B960;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E40;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802BD0A0;
__declspec(section ".data") extern M2C_UNK lbl_802D7DF8;
__declspec(section ".data") extern M2C_UNK lbl_802D80D0;
__declspec(section ".data") extern M2C_UNK lbl_802D94D0;
extern f32 lbl_80385AA8;
extern f32 lbl_80385B08;
extern s32 lbl_80385B14;
extern f32 lbl_803862F0;
extern f32 lbl_803862F4;
extern f32 lbl_803862F8;
extern f32 lbl_803862FC;
extern f32 lbl_80386300;
extern f32 lbl_80386304;
extern f32 lbl_80386308;
extern f32 lbl_8038630C;
extern f32 lbl_80386310;
extern f32 lbl_80386314;
extern s16 lbl_80386318;
extern s32 lbl_8038631C;
extern f32 lbl_80386320;
extern f32 lbl_80386324;
extern u32 lbl_80386328;
extern u8 lbl_8038632C;
extern const f32 lbl_80389D40;
extern const f32 lbl_80389D50;
extern const f32 lbl_80389D54;
extern const f32 lbl_80389D58;
extern const f32 lbl_80389D5C;
extern const f32 lbl_80389D60;
extern const f32 lbl_80389D64;
extern const f32 lbl_80389D70;
extern const f32 lbl_80389D74;
extern const f32 lbl_80389D78;
extern const f32 lbl_80389D80;
extern f32 lbl_80389D84;
extern f64 lbl_80389D88;
extern const f64 lbl_80389D90;
extern const f32 lbl_80389D98;
extern f32 lbl_80389D9C;
extern f32 lbl_80389DA8;
extern f32 lbl_80389DB0;
extern f32 lbl_80389DB4;
extern const f32 lbl_80389DB8;
extern f32 lbl_80389DBC;
extern f32 lbl_80389DC8;
extern f32 lbl_80389DCC;
extern f32 lbl_80389DD0;
extern const f32 lbl_80389DD4;
extern const f32 lbl_80389DD8;
extern const f32 lbl_80389DDC;
extern const f32 lbl_80389DE0;
extern f32 lbl_80389DE4;
extern const f32 lbl_80389DE8;
extern const f32 lbl_80389DEC;
extern const f32 lbl_80389DF0;
extern const f32 lbl_80389DF4;
extern f32 lbl_80389DF8;
extern const f32 lbl_80389DFC;
extern const f32 lbl_80389E00;
extern const f32 lbl_80389E04;
extern const f32 lbl_80389E08;
extern f32 lbl_80389E0C;
extern const f32 lbl_80389E10;
extern const f32 lbl_80389E14;
extern f32 lbl_80389E18;

    extern M2C_UNK arg_sp7C;
    extern M2C_UNK arg_sp80;
    extern M2C_UNK arg_sp78;
    extern M2C_UNK arg_sp84;
    extern M2C_UNK arg_sp18;
    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_sp10;
    extern M2C_UNK arg_spC;
    extern M2C_UNK arg_sp8;
    extern M2C_UNK arg_sp38;
    extern M2C_UNK arg_sp48;
u32 fn_800FEFBC(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, void *arg_sp0, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp40, f32 arg_sp44, M2C_UNK arg_sp50, f32 arg_sp70, f32 arg_sp74, f32 arg_sp88, f32 arg_sp8C, M2C_UNK arg_sp90, M2C_UNK arg_spD0) {
    M2C_UNK *var_r28;
    M2C_UNK *var_r28_2;
    M2C_UNK *var_r28_3;
    f32 *var_r29;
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
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f0_5;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f4;
    f32 var_f4_2;
    f32 var_f5;
    f64 temp_f1_10;
    f64 temp_f1_5;
    f64 temp_f1_6;
    f64 temp_f1_7;
    f64 temp_f1_8;
    f64 temp_f1_9;
    s16 var_r4;
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r21;
    s32 temp_r22;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r3_3;
    s32 temp_r3_8;
    s32 temp_r3_9;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r21;
    s32 var_r26;
    u16 temp_r0_2;
    u32 temp_r5;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r25;
    u32 var_r27;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r4_2;
    u8 *temp_r23;
    void *temp_r23_2;
    void *temp_r24;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r4;
    void *temp_r5_2;
    void *temp_r5_3;
    void *temp_r6;
    void *temp_r8;

    u8 *sp;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    var_r3 = arg0;
    var_f1 = farg0;
    *(sp + (-0x180 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    temp_r22 = lbl_80385B14;
    if (((u32) lbl_80386328 != 0) && !(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x10) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x168) == 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 1) && ((s32) lbl_80385B14 < 4) && (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) || ((u8) M2C_FIELD(&lbl_802A2E40, u8 *, 8) != 0))) {
        temp_r21 = (s8) M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r22 * 0x48)), u8 *, 0x13) == 1;
        if ((s32) arg1 != 0) {
            var_r25 = lbl_80386328;
        } else {
            var_r25 = var_r3;
        }
        temp_r24 = (u8 *)&lbl_802D94D0 + (lbl_80385B14 * 0x38);
        var_r3 = (u32) (s8) M2C_FIELD(temp_r24, u8 *, 0x28);
        if (var_r3 != 0) {
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) != 6) {
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) < 6) {
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) != 1) {

                        } else {
                            goto block_18;
                        }
                    } else if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) != 0xA) {

                    } else {
                        goto block_18;
                    }
                } else {
block_18:
                    if (*((u8 *)&lbl_802BD0A0 + (lbl_80385B14 * 2)) & 0x800) {
                        var_f1 = M2C_BITWISE(f32, fn_80101A0C((u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E), 1U, (u32) &lbl_802A2B60, lbl_80386328, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D), ((s32)0), ((s32)0)));
                    } else {
                        var_f1 = M2C_BITWISE(f32, fn_80101A0C((u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E), 0U, (u32) &lbl_802A2B60, lbl_80386328, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D), ((s32)0), ((s32)0)));
                    }
                }
            }
            temp_r26 = temp_r22 * 4;
            temp_r23_2 = (void *) (var_r25 + temp_r26);
            if ((s32) M2C_FIELD(temp_r23_2, s32 *, 0x140) != temp_r21) {
                fn_800FE4A0((u32) temp_r22, (u32) M2C_FIELD(temp_r24, u16 *, 0x18), var_f1, ((s32)0), ((s32)0), ((s32)0));
            }
            M2C_FIELD(temp_r23_2, s32 *, 0x140) = temp_r21;
            temp_r5 = lbl_80385B14 * 4;
            temp_f4 = *((u8 *)&lbl_802D7DF8 + temp_r5);
            lbl_80386300 = lbl_80389DC8;
            lbl_80386304 = lbl_80389DC8;
            lbl_80386308 = lbl_80389DCC;
            lbl_8038630C = lbl_80389DCC;
            lbl_80386310 = lbl_80389DD0;
            lbl_80386314 = lbl_80389DD0 * temp_f4;
            if ((u16) M2C_FIELD(((u8 *)&lbl_802D94D0 + (lbl_80385B14 * 0x38)), u16 *, 0x18) == 1) {
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                    lbl_80386320 = lbl_80389D5C;
                    lbl_80386324 = lbl_80389D5C;
                } else {
                    lbl_80386320 = lbl_80389D5C;
                    lbl_80386324 = lbl_80389D5C;
                }
                lbl_803862F8 = lbl_80389DD4;
                lbl_803862FC = lbl_80389DD8 * temp_f4;
            } else {
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                    lbl_80386320 = lbl_80389D78;
                    lbl_80386324 = lbl_80389D78;
                } else {
                    lbl_80386320 = lbl_80389D5C;
                    lbl_80386324 = lbl_80389D78;
                }
                temp_f5 = lbl_80389DC8 * lbl_80386320;
                temp_f3 = lbl_80389DDC - temp_f5;
                temp_f0 = temp_f5 * lbl_80389DA8;
                temp_f2 = -((temp_f5 * temp_f4) - -((lbl_80389DE4 * temp_f4) - lbl_80389DE0));
                lbl_803862F0 = temp_f3;
                lbl_803862F4 = temp_f2;
                lbl_803862F8 = temp_f3 + temp_f0;
                lbl_803862FC = (temp_f0 * temp_f4) + temp_f2;
            }
            M2C_FIELD(var_r25, f32 *, 0x60) = (f32) lbl_80389D5C;
            M2C_FIELD(var_r25, f32 *, 0x64) = (f32) lbl_80389D5C;
            if ((s32) M2C_FIELD(var_r25, s32 *, 0x3C) == 0) {
                var_f1_2 = M2C_BITWISE(f32, fn_80101A0C(M2C_FIELD(var_r25, u32 *, 0x38), 1U, temp_r5, ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                var_r27 = 0;
                var_r28 = &lbl_802D94D0;
                do {
                    M2C_FIELD(var_r28, s8 *, 0x28) = 1;
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 1) {
                        var_f1_2 = M2C_BITWISE(f32, fn_800FE4A0(var_r27, 3U, var_f1_2, ((s32)0), ((s32)0), ((s32)0)));
                    }
                    var_r27 += 1;
                    var_r28 += 0x38;
                } while ((s32) var_r27 < 4);
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                    var_f0 = lbl_80389D5C;
                } else {
                    var_f0 = lbl_80389D78;
                }
                lbl_80386320 = var_f0;
                lbl_80386318 = 0;
                M2C_FIELD(var_r25, s32 *, 0x3C) = 1;
            }
            fn_8015D1C4();
            temp_r23 = (unsigned char *) (var_r25 + 0x40);
            if ((u16) M2C_FIELD(temp_r24, u16 *, 0x18) == 3) {
                fn_800FADE0(lbl_803862F8, lbl_803862FC, lbl_80389DE8, lbl_80386308, lbl_8038630C);
                fn_800FAF2C((float *) (float *) temp_r23, temp_r23 + 4, (float *) temp_r23 + 0x20, (float *) temp_r23 + 0x24);
                M2C_FIELD(temp_r23, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x20) * lbl_80386320);
                M2C_FIELD(temp_r23, f32 *, 0x24) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x24) * lbl_80386320);
                fn_8016F89C((u32) temp_r23);
                M2C_FIELD(temp_r23, f32 *, 8) = (f32) lbl_80389DA8;
            }
            temp_r27 = temp_r21 * 4;
            var_r29 = &arg_sp70;
            var_r28_2 = &arg_sp50;
            var_r21 = 0;
            temp_f4_2 = M2C_FIELD(temp_r24, f32 *, 0x24);
            temp_f5_2 = M2C_FIELD((lbl_8038631C + temp_r27), f32 *, 0x30);
            temp_f6 = M2C_FIELD(temp_r24, f32 *, 0x2C);
            temp_f8 = ((f32) M2C_FIELD(temp_r24, u16 *, 0x1E) * temp_f4_2) / temp_f5_2;
            temp_f7 = M2C_FIELD(temp_r24, f32 *, 0x30);
            temp_f3_2 = ((f32) M2C_FIELD(temp_r24, u16 *, 0x20) * temp_f4_2) / temp_f5_2;
            temp_f4_3 = -temp_f8 * temp_f6;
            temp_f5_3 = temp_f8 * (lbl_80389D5C - temp_f6);
            arg_sp70 = temp_f4_3;
            temp_f1 = -temp_f3_2 * temp_f7;
            arg_sp78 = temp_f4_3;
            temp_f0_2 = temp_f3_2 * (lbl_80389D5C - temp_f7);
            arg_sp80 = temp_f5_3;
            arg_sp74 = temp_f1;
            arg_sp7C = temp_f0_2;
            arg_sp84 = temp_f1;
            arg_sp88 = temp_f5_3;
            arg_sp8C = temp_f0_2;
            do {
                fn_8003A1A4(var_r28_2, var_r29, -M2C_FIELD(temp_r24, s32 *, 0x14));
                var_r21 += 1;
                temp_r3 = (void *) (temp_r27 + lbl_8038631C);
                var_r29 += 8;
                M2C_FIELD(var_r28_2, f32 *, 0) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x20) * ((M2C_FIELD(temp_r24, f32 *, 0) + M2C_FIELD(var_r28_2, f32 *, 0)) - M2C_FIELD(temp_r3, f32 *, 0x10)));
                M2C_FIELD(var_r28_2, f32 *, 4) = (f32) (M2C_FIELD(temp_r3, f32 *, 0x20) * ((M2C_FIELD(temp_r24, f32 *, 8) + M2C_FIELD(var_r28_2, f32 *, 4)) - M2C_FIELD(temp_r3, f32 *, 0x18)));
                var_r28_2 += 8;
            } while (var_r21 < 4);
            if ((s8) lbl_8038632C == 0) {
                temp_r3_2 = (u8 *)&lbl_8025B960 + 0x1424;
                temp_r5_2 = (u8 *)&lbl_8025B960 + 0x1434;
                M2C_FIELD(&lbl_8025B960, f32 *, 0x1434) = (f32) ((f32) M2C_FIELD(&lbl_8025B960, s32 *, 0x1424) / lbl_80389DEC);
                lbl_8038632C = 1;
                M2C_FIELD(temp_r5_2, f32 *, 4) = (f32) ((f32) M2C_FIELD(temp_r3_2, s32 *, 4) / lbl_80389DEC);
                M2C_FIELD(temp_r5_2, f32 *, 8) = (f32) ((f32) M2C_FIELD(temp_r3_2, s32 *, 8) / lbl_80389DEC);
                M2C_FIELD(temp_r5_2, f32 *, 0xC) = (f32) ((f32) M2C_FIELD(temp_r3_2, s32 *, 0xC) / lbl_80389DEC);
            }
            M2C_FIELD(var_r25, f32 *, 0xA0) = (f32) lbl_80389D50;
            M2C_FIELD(var_r25, f32 *, 0xA4) = (f32) lbl_80389DB0;
            M2C_FIELD(var_r25, f32 *, 0xA8) = (f32) lbl_80389DB4;
            M2C_FIELD(var_r25, f32 *, 0xAC) = (f32) lbl_80389D5C;
            if ((u16) M2C_FIELD(temp_r24, u16 *, 0x18) == 1) {
                if ((M2C_FIELD(var_r25, u16 *, 0x160) & 1) && (M2C_FIELD(((u8 *)&lbl_8029A8B0 + (temp_r22 * 0x98)), s32 *, 8) & 0x100)) {
                    M2C_FIELD(var_r25, s32 *, 0x164) = 1;
                }
                temp_r8 = (u8 *)&lbl_8029A8B0 + (temp_r22 * 0x98);
                temp_r3_3 = M2C_FIELD(temp_r8, s32 *, 8);
                if (temp_r3_3 & 0x100) {
                    if ((s32) M2C_FIELD(var_r25, s32 *, 0x164) == 0) {
                        M2C_FIELD((var_r25 + temp_r26), f32 *, 0x90) = (f32) lbl_80389D64;
                    }
                } else if (temp_r3_3 != 0) {
                    if (!(temp_r3_3 & 0x1000) && !(temp_r3_3 & 1) && !(temp_r3_3 & 2)) {
                        M2C_FIELD((var_r25 + temp_r26), f32 *, 0x90) = (f32) lbl_80389D64;
                    }
                } else {
                    M2C_FIELD(var_r25, s32 *, 0x164) = 0;
                    if (((s16) ((s16) M2C_FIELD(temp_r8, s16 *, 0x5A) >> 4) != 0) || ((s16) ((s16) M2C_FIELD(temp_r8, s16 *, 0x5C) >> 4) != 0) || ((s16) ((s16) M2C_FIELD(temp_r8, s16 *, 0x56) >> 4) != 0) || ((s16) ((s16) M2C_FIELD(temp_r8, s16 *, 0x58) >> 4) != 0) || ((s16) ((s16) M2C_FIELD(temp_r8, s16 *, 0x70) >> 4) != 0) || ((s16) ((s16) M2C_FIELD(temp_r8, s16 *, 0x6E) >> 4) != 0)) {
                        M2C_FIELD((var_r25 + temp_r26), f32 *, 0x90) = (f32) lbl_80389D64;
                    }
                }
                temp_r4 = (void *) (var_r25 + temp_r26);
                M2C_FIELD(var_r25, u16 *, 0x160) = (u16) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148);
                M2C_FIELD(temp_r4, f32 *, 0x90) = (f32) (M2C_FIELD(temp_r4, f32 *, 0x90) - lbl_80385B08);
                if (M2C_FIELD(temp_r4, f32 *, 0x90) < lbl_80389D50) {
                    M2C_FIELD(temp_r4, f32 *, 0x90) = (f32) lbl_80389D50;
                    var_r4 = 0;
                } else {
                    var_r4 = 1;
                }
                if (((u16) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) == 0) && !(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
                    if (var_r4 != 0) {
                        temp_r3_4 = (void *) (var_r25 + (temp_r22 * 0x10));
                        M2C_FIELD(temp_r3_4, f32 *, 0xCC) = (f32) -((lbl_80389DF0 * lbl_80385B08) - M2C_FIELD(temp_r3_4, f32 *, 0xCC));
                        M2C_FIELD(temp_r3_4, f32 *, 0x10C) = (f32) -((lbl_80389DF0 * lbl_80385B08) - M2C_FIELD(temp_r3_4, f32 *, 0x10C));
                        temp_f2_2 = M2C_FIELD(temp_r3_4, f32 *, 0xCC);
                        var_f0_2 = M2C_FIELD(var_r25, f32 *, 0xAC) * lbl_80389DF4;
                        if (temp_f2_2 < var_f0_2) {

                        } else {
                            var_f0_2 = temp_f2_2;
                        }
                        M2C_FIELD(temp_r3_4, f32 *, 0xCC) = var_f0_2;
                        temp_f2_3 = M2C_FIELD(temp_r3_4, f32 *, 0x10C);
                        var_f0_3 = M2C_FIELD(var_r25, f32 *, 0xBC) * lbl_80389DF4;
                        if (temp_f2_3 < var_f0_3) {

                        } else {
                            var_f0_3 = temp_f2_3;
                        }
                        M2C_FIELD(temp_r3_4, f32 *, 0x10C) = var_f0_3;
                    } else {
                        temp_r3_5 = (void *) (var_r25 + (temp_r22 * 0x10));
                        M2C_FIELD(temp_r3_5, f32 *, 0xCC) = (f32) ((lbl_80389DF0 * lbl_80385B08) + M2C_FIELD(temp_r3_5, f32 *, 0xCC));
                        M2C_FIELD(temp_r3_5, f32 *, 0x10C) = (f32) ((lbl_80389DF0 * lbl_80385B08) + M2C_FIELD(temp_r3_5, f32 *, 0x10C));
                        temp_f1_2 = M2C_FIELD(temp_r3_5, f32 *, 0xCC);
                        var_f0_4 = M2C_FIELD(var_r25, f32 *, 0xAC);
                        if (temp_f1_2 > var_f0_4) {

                        } else {
                            var_f0_4 = temp_f1_2;
                        }
                        M2C_FIELD(temp_r3_5, f32 *, 0xCC) = var_f0_4;
                        temp_f1_3 = M2C_FIELD(temp_r3_5, f32 *, 0x10C);
                        var_f0_5 = M2C_FIELD(var_r25, f32 *, 0xBC);
                        if (temp_f1_3 > var_f0_5) {

                        } else {
                            var_f0_5 = temp_f1_3;
                        }
                        M2C_FIELD(temp_r3_5, f32 *, 0x10C) = var_f0_5;
                    }
                }
                temp_r6 = (void *) (lbl_8038631C + temp_r27);
                temp_f2_4 = (lbl_80389D5C / M2C_FIELD(temp_r6, f32 *, 0x20)) * lbl_80389DFC;
                arg_sp8 = lbl_80389E08;
                arg_spC = lbl_80389D50;
                arg_sp10 = lbl_80389DB8;
                arg_sp14 = lbl_80389DBC;
                arg_sp18 = lbl_80389D74;
                temp_f30 = M2C_FIELD(temp_r6, f32 *, 0x40) + (lbl_80389DF8 + (M2C_FIELD(temp_r24, f32 *, 8) / temp_f2_4));
                temp_f31 = M2C_FIELD(temp_r6, f32 *, 0x38) + (lbl_80389DF8 + (M2C_FIELD(temp_r24, f32 *, 0) / temp_f2_4));
                fn_800FAE3C(lbl_803862F8, lbl_803862FC, lbl_80389E00, lbl_80389E04, lbl_80389E04, lbl_80389D50, lbl_80389D50, lbl_80389E08);
                if ((s32) arg1 != 0) {
                    M2C_FIELD(temp_r23, f32 *, 0x30) = (f32) lbl_80389D50;
                    M2C_FIELD(temp_r23, f32 *, 0x34) = (f32) lbl_80389DB8;
                    M2C_FIELD(temp_r23, f32 *, 0x38) = (f32) lbl_80389DBC;
                    M2C_FIELD(temp_r23, f32 *, 0x3C) = (f32) lbl_80389D74;
                } else {
                    temp_r3_6 = (void *) (var_r25 + (temp_r22 * 0x10));
                    M2C_FIELD(temp_r23, f32 *, 0x30) = (f32) M2C_FIELD(temp_r3_6, f32 *, 0x100);
                    M2C_FIELD(temp_r23, f32 *, 0x34) = (f32) M2C_FIELD(temp_r3_6, f32 *, 0x104);
                    M2C_FIELD(temp_r23, f32 *, 0x38) = (f32) M2C_FIELD(temp_r3_6, f32 *, 0x108);
                    M2C_FIELD(temp_r23, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r3_6, f32 *, 0x10C);
                }
                arg_sp28 = lbl_80389D5C;
                arg_sp2C = lbl_80389D5C;
                fn_800FAF2C(temp_r23, temp_r23 + 4, &arg_sp2C, &arg_sp28);
                M2C_FIELD(temp_r23, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x20) * arg_sp2C);
                M2C_FIELD(temp_r23, f32 *, 0x24) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x24) * arg_sp28);
                M2C_FIELD(temp_r23, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x20) * lbl_80386320);
                M2C_FIELD(temp_r23, f32 *, 0x24) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x24) * lbl_80386320);
                M2C_FIELD(temp_r23, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x20) * lbl_80389E0C);
                M2C_FIELD(temp_r23, f32 *, 0x24) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x24) * lbl_80389E0C);
                fn_8016F89C((u32) temp_r23);
                temp_f5_4 = M2C_FIELD((lbl_8038631C + temp_r27), f32 *, 0x30);
                temp_f4_4 = lbl_80389DD0 / temp_f5_4;
                temp_f8_2 = lbl_80389D80 * temp_f5_4;
                arg_sp8 = temp_f8_2;
                arg_spC = lbl_80389D50;
                arg_sp10 = lbl_80389D50;
                arg_sp14 = lbl_80389D50;
                arg_sp18 = lbl_80389D50;
                fn_800FAE3C(lbl_803862F8, lbl_803862FC, lbl_80389DE8, temp_f4_4, temp_f4_4, -((temp_f4_4 * lbl_80389DA8) - temp_f31), -((temp_f4_4 * lbl_80389DA8) - temp_f30), temp_f8_2);
                if ((s32) arg1 != 0) {
                    M2C_FIELD(temp_r23, f32 *, 0x30) = (f32) lbl_80389D50;
                    M2C_FIELD(temp_r23, f32 *, 0x34) = (f32) lbl_80389DB0;
                    M2C_FIELD(temp_r23, f32 *, 0x38) = (f32) lbl_80389DB4;
                    M2C_FIELD(temp_r23, f32 *, 0x3C) = (f32) lbl_80389D5C;
                } else {
                    temp_r3_7 = (void *) (var_r25 + (temp_r22 * 0x10));
                    M2C_FIELD(temp_r23, f32 *, 0x30) = (f32) M2C_FIELD(temp_r3_7, f32 *, 0xC0);
                    M2C_FIELD(temp_r23, f32 *, 0x34) = (f32) M2C_FIELD(temp_r3_7, f32 *, 0xC4);
                    M2C_FIELD(temp_r23, f32 *, 0x38) = (f32) M2C_FIELD(temp_r3_7, f32 *, 0xC8);
                    M2C_FIELD(temp_r23, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r3_7, f32 *, 0xCC);
                }
                arg_sp28 = lbl_80389D5C;
                arg_sp2C = lbl_80389D5C;
                fn_800FAF2C(temp_r23, temp_r23 + 4, &arg_sp2C, &arg_sp28);
                M2C_FIELD(temp_r23, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x20) * arg_sp2C);
                M2C_FIELD(temp_r23, f32 *, 0x24) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x24) * arg_sp28);
                M2C_FIELD(temp_r23, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x20) * lbl_80386320);
                M2C_FIELD(temp_r23, f32 *, 0x24) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x24) * lbl_80386320);
                fn_8016F89C((u32) temp_r23);
            }
            if ((u16) M2C_FIELD(temp_r24, u16 *, 0x18) == 1) {
                M2C_FIELD(temp_r24, s32 *, 0x14) = 0;
            }
            fn_8015D1C4();
            fn_8015D8DC(((s32)0), ((s32)0), ((s32)0));
            fn_8015D8DC((s32) (lbl_8038631C + temp_r27), ((s32)0), ((s32)0));
            fn_8015D8DC(((s32)0), ((s32)0), ((s32)0));
            if ((u16) M2C_FIELD(temp_r24, u16 *, 0x18) == 1) {
                temp_ret = fn_8015D660((u32) M2C_FIELD(temp_r24, s32 *, 0x14), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                var_r3_2 = temp_ret;
                var_r4_2 = (u32) (u64) temp_ret;
            } else {
                temp_ret_2 = fn_8015D660(M2C_FIELD(temp_r24, s32 *, 0x14) + 0x8000, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                var_r3_2 = temp_ret_2;
                var_r4_2 = (u32) (u64) temp_ret_2;
            }
            fn_8015D840((s32) var_r3_2, (s32) var_r4_2, ((s32)0));
            fn_8015D25C(&arg_spD0);
            fn_8015D1C4();
            if ((u16) M2C_FIELD(temp_r24, u16 *, 0x18) != 1) {
                fn_8015D660(M2C_FIELD(temp_r24, s32 *, 0x14) + 0x8000, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            }
            fn_8015D840(((s32)0), ((s32)0), ((s32)0));
            fn_8015D25C(&arg_sp90);
            if ((s16) M2C_FIELD(temp_r24, s16 *, 0x2A) != 1) {
                fn_8015D214((s32) &arg_spD0);
                temp_r0 = M2C_FIELD(temp_r24, s16 *, 0x34) * 0x28;
                arg_sp48 = lbl_80389D5C;
                temp_r5_3 = (u8 *)&lbl_802D80D0 + temp_r0;
                arg_sp40 = *((u8 *)&lbl_802D80D0 + temp_r0);
                arg_sp44 = M2C_FIELD(temp_r5_3, f32 *, 8);
                fn_8015EA1C(&arg_sp40, &arg_sp40, (s32) temp_r5_3, (s32) &lbl_802D80D0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_800FADE0(arg_sp40 + lbl_803862F8, (arg_sp44 * *((u8 *)&lbl_802D7DF8 + temp_r26)) + lbl_803862FC, lbl_80389D50, lbl_80389D54, lbl_80389D54);
                temp_r0_2 = M2C_FIELD(temp_r24, u16 *, 0x18);
                if (temp_r0_2 == 3) {
                    M2C_FIELD(temp_r23, f32 *, 8) = (f32) lbl_80389D60;
                    M2C_FIELD(temp_r23, s32 *, 0x28) = (s32) ((M2C_FIELD(temp_r24, s32 *, 0x14) + 0x10000 + (0x8000 - M2C_FIELD(((u8 *)&lbl_802D80D0 + (M2C_FIELD(temp_r24, s16 *, 0x34) * 0x28)), s32 *, 0x14))) - 0x8000);
                } else if (temp_r0_2 == 1) {
                    M2C_FIELD(temp_r23, f32 *, 8) = (f32) lbl_80389D70;
                    M2C_FIELD(temp_r23, s32 *, 0x28) = (s32) (M2C_FIELD(temp_r24, s32 *, 0x14) + 0x10000 + (0x8000 - M2C_FIELD(((u8 *)&lbl_802D80D0 + (M2C_FIELD(temp_r24, s16 *, 0x34) * 0x28)), s32 *, 0x14)));
                }
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                    M2C_FIELD(temp_r23, f32 *, 0x20) = (f32) lbl_80389D40;
                    M2C_FIELD(temp_r23, f32 *, 0x24) = (f32) lbl_80389D40;
                } else {
                    M2C_FIELD(temp_r23, f32 *, 0x20) = (f32) lbl_80389D5C;
                    M2C_FIELD(temp_r23, f32 *, 0x24) = (f32) lbl_80389D5C;
                }
                arg_sp28 = lbl_80389D5C;
                arg_sp2C = lbl_80389D5C;
                fn_800FAF2C(temp_r23, temp_r23 + 4, &arg_sp2C, &arg_sp28);
                M2C_FIELD(temp_r23, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x20) * arg_sp2C);
                M2C_FIELD(temp_r23, f32 *, 0x24) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x24) * arg_sp28);
                M2C_FIELD(temp_r23, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x20) * lbl_80386324);
                M2C_FIELD(temp_r23, f32 *, 0x24) = (f32) (M2C_FIELD(temp_r23, f32 *, 0x24) * lbl_80386324);
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) && ((u16) M2C_FIELD(temp_r24, u16 *, 0x18) == 3)) {
                    M2C_FIELD(temp_r23, s32 *, 0x44) = 0x10003214;
                }
                if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 7) {
                    temp_r0_3 = M2C_FIELD(((u8 *)&lbl_802D80D0 + (M2C_FIELD(temp_r24, s16 *, 0x34) * 0x28)), s32 *, 0x18);
                    if ((temp_r0_3 == 7) && ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) == 0)) {
                        M2C_FIELD(temp_r23, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x68);
                    } else if ((temp_r0_3 == 8) && ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) == 1)) {
                        M2C_FIELD(temp_r23, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x6C);
                    } else if ((temp_r0_3 == 9) && ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) == 2)) {
                        M2C_FIELD(temp_r23, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x70);
                    } else if ((temp_r0_3 == 0xA) && ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 8) == 3)) {
                        M2C_FIELD(temp_r23, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8025B960, s32 *, 0x74);
                    }
                }
                fn_8016F89C((u32) temp_r23);
            }
            var_r28_3 = &lbl_802D80D0;
            var_r26 = 0;
loop_174:
            if (var_r26 < (s16) lbl_80386318) {
                if ((var_r26 != (s16) M2C_FIELD(temp_r24, s16 *, 0x34)) && ((s8) M2C_FIELD(var_r28_3, u8 *, 0x1C) == 0)) {
                    fn_8015D214((s32) &arg_sp90);
                    arg_sp30 = M2C_FIELD(var_r28_3, f32 *, 0);
                    arg_sp34 = M2C_FIELD(var_r28_3, f32 *, 8);
                    arg_sp38 = lbl_80389D50;
                    fn_8015EA1C(&arg_sp30, &arg_sp30, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    M2C_FIELD(var_r28_3, f32 *, 0xC) = arg_sp30;
                    M2C_FIELD(var_r28_3, f32 *, 0x10) = arg_sp34;
                    if ((u16) M2C_FIELD(temp_r24, u16 *, 0x18) == 1) {
                        if (!(arg_sp30 < arg_sp70) && !(arg_sp30 > arg_sp88) && !(arg_sp34 < arg_sp74)) {
                            if (arg_sp34 > arg_sp8C) {

                            } else {
                                goto block_172;
                            }
                        }
                    } else {
                        temp_f1_4 = lbl_80389D84 * arg_sp70;
                        var_f4 = 2.0f * (temp_f1_4 * temp_f1_4);
                        if (var_f4 > lbl_80389D50) {
                            temp_f1_5 = __frsqrte(var_f4);
                            temp_f1_6 = lbl_80389D88 * temp_f1_5 * -(((f64) var_f4 * (temp_f1_5 * temp_f1_5)) - lbl_80389D90);
                            temp_f1_7 = lbl_80389D88 * temp_f1_6 * -(((f64) var_f4 * (temp_f1_6 * temp_f1_6)) - lbl_80389D90);
                            var_f4 = (f32) ((f64) var_f4 * (lbl_80389D88 * temp_f1_7 * -(((f64) var_f4 * (temp_f1_7 * temp_f1_7)) - lbl_80389D90)));
                        } else if (var_f4 < lbl_80389D50) {
                            var_f4 = lbl_80385AA8;
                        } else {
                            arg_sp24 = var_f4;
                            temp_r3_8 = M2C_BITWISE(s32, arg_sp24) & 0x7F800000;
                            if (temp_r3_8 != 0x7F800000) {
                                if (temp_r3_8 < 0x7F800000) {
                                    if (temp_r3_8 != 0) {
                                        goto block_148;
                                    }
                                    if (M2C_BITWISE(s32, arg_sp24) & 0x7FFFFF) {
                                        var_r0 = 5;
                                    } else {
                                        var_r0 = 3;
                                    }
                                } else {
block_148:
                                    var_r0 = 4;
                                }
                            } else if (M2C_BITWISE(s32, arg_sp24) & 0x7FFFFF) {
                                var_r0 = 1;
                            } else {
                                var_r0 = 2;
                            }
                            if (var_r0 == 1) {
                                var_f4 = lbl_80385AA8;
                            }
                        }
                        var_f5 = var_f4;
                        var_f4_2 = (arg_sp30 * arg_sp30) + (arg_sp34 * arg_sp34);
                        if (var_f4_2 > lbl_80389D50) {
                            temp_f1_8 = __frsqrte(var_f4_2);
                            temp_f1_9 = lbl_80389D88 * temp_f1_8 * -(((f64) var_f4_2 * (temp_f1_8 * temp_f1_8)) - lbl_80389D90);
                            temp_f1_10 = lbl_80389D88 * temp_f1_9 * -(((f64) var_f4_2 * (temp_f1_9 * temp_f1_9)) - lbl_80389D90);
                            var_f4_2 = (f32) ((f64) var_f4_2 * (lbl_80389D88 * temp_f1_10 * -(((f64) var_f4_2 * (temp_f1_10 * temp_f1_10)) - lbl_80389D90)));
                        } else if (var_f4_2 < lbl_80389D50) {
                            var_f4_2 = lbl_80385AA8;
                        } else {
                            arg_sp20 = var_f4_2;
                            temp_r3_9 = M2C_BITWISE(s32, arg_sp20) & 0x7F800000;
                            if (temp_r3_9 != 0x7F800000) {
                                if (temp_r3_9 < 0x7F800000) {
                                    if (temp_r3_9 != 0) {
                                        goto block_165;
                                    }
                                    if (M2C_BITWISE(s32, arg_sp20) & 0x7FFFFF) {
                                        var_r0_2 = 5;
                                    } else {
                                        var_r0_2 = 3;
                                    }
                                } else {
block_165:
                                    var_r0_2 = 4;
                                }
                            } else if (M2C_BITWISE(s32, arg_sp20) & 0x7FFFFF) {
                                var_r0_2 = 1;
                            } else {
                                var_r0_2 = 2;
                            }
                            if (var_r0_2 == 1) {
                                var_f4_2 = lbl_80385AA8;
                            }
                        }
                        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x14) && ((s32) M2C_FIELD(var_r28_3, s32 *, 0x18) == 1)) {
                            var_f5 *= lbl_80389D80;
                        }
                        if (!(var_f4_2 > var_f5)) {
block_172:
                            M2C_FIELD(var_r28_3, f32 *, 0xC) = (f32) lbl_80389D50;
                            M2C_FIELD(var_r28_3, f32 *, 0x10) = (f32) lbl_80389D50;
                        }
                    }
                }
                var_r28_3 += 0x28;
                var_r26 += 1;
                goto loop_174;
            }
            if ((u16) M2C_FIELD(temp_r24, u16 *, 0x18) == 1) {
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x1EU, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x11U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x12U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x13U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x14U, 0U, ((s32)0), ((s32)0), lbl_80389D98, lbl_80389D98, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x15U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x16U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x17U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x18U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 5U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 6U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 4U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x10U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xFU, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xBU, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xEU, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xDU, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xCU, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xAU, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 9U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 8U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 7U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 3U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 1U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                    return fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x19U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                }
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x1EU, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x11U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x12U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x13U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x14U, 0U, ((s32)0), ((s32)0), lbl_80389D9C, lbl_80389D9C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x15U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x16U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x17U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x18U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 5U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 6U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 4U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x10U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xFU, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xBU, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xEU, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xDU, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xCU, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xAU, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 9U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 8U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 7U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 3U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 1U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                return fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x19U, 0U, ((s32)0), ((s32)0), lbl_80389D58, lbl_80389D58, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            }
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x1EU, 0U, ((s32)0), ((s32)0), lbl_80389E10, lbl_80389E10, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x11U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x12U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 2U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x13U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x14U, 0U, ((s32)0), ((s32)0), lbl_80389D98, lbl_80389D98, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x15U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x16U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x17U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x18U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 6U, 0U, ((s32)0), ((s32)0), lbl_80389D98, lbl_80389D98, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 4U, 0U, ((s32)0), ((s32)0), lbl_80389D98, lbl_80389D98, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 5U, 0U, ((s32)0), ((s32)0), lbl_80389D98, lbl_80389D98, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xCU, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xDU, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xEU, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xFU, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x10U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 7U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 8U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 9U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xAU, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xBU, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 3U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 1U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
                return fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x19U, 0U, ((s32)0), ((s32)0), lbl_80389E14, lbl_80389E14, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            }
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x1EU, 0U, ((s32)0), ((s32)0), lbl_80389D80, lbl_80389D80, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x11U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x12U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 2U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x13U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x14U, 0U, ((s32)0), ((s32)0), lbl_80389E18, lbl_80389E18, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x15U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x16U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x17U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x18U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 6U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 4U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 5U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xCU, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xDU, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xEU, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xFU, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0x10U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 7U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 8U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 9U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xAU, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 0xBU, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 3U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            var_r3 = fn_801012D4((u32) temp_r23, (u32) &arg_spD0, 1U, 0U, ((s32)0), ((s32)0), lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C, lbl_80389D5C);
            /* Duplicate return node #182. Try simplifying control flow for better match */
            return var_r3;
        }
        /* Duplicate return node #182. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
