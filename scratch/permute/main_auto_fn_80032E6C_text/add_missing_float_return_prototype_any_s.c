#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A368;
__declspec(section ".data") extern M2C_UNK lbl_80226790;
__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B27B0;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B08;
extern f32 lbl_80385CE8;
extern f32 lbl_80385CEC;
extern f32 lbl_80385CF0;
extern f32 lbl_80385CF4;
extern s32 lbl_80385D00;
extern const f32 lbl_80387370;
extern const f64 lbl_80387378;
extern const f32 lbl_80387380;
extern const f32 lbl_80387384;
extern const f32 lbl_80387388;
extern const f32 lbl_8038738C;
extern const f32 lbl_80387390;
extern const f32 lbl_80387394;
extern f32 lbl_80387398;
extern f32 lbl_8038739C;
extern f32 lbl_803873A0;
extern const f32 lbl_803873A4;
extern const f32 lbl_803873A8;
extern f32 lbl_803873AC;
extern f32 lbl_803873B0;
extern f32 lbl_803873B4;
extern const f32 lbl_803873B8;
extern const f32 lbl_803873BC;
extern const f32 lbl_803873C0;
extern f32 lbl_803873C4;
extern const f32 lbl_803873C8;

extern void *memcpy(...);
    extern M2C_UNK arg_spD4;
    extern M2C_UNK arg_spE4;
    extern M2C_UNK arg_spE0;
    extern M2C_UNK arg_spD8;
    extern M2C_UNK arg_spF4;
    extern M2C_UNK arg_spF0;
    extern M2C_UNK arg_spE8;
    extern M2C_UNK arg_sp114;
    extern M2C_UNK arg_sp110;
    extern M2C_UNK arg_sp10C;
    extern M2C_UNK arg_sp108;
    extern M2C_UNK arg_sp104;
    extern M2C_UNK arg_sp100;
    extern M2C_UNK arg_spFC;
    extern M2C_UNK arg_sp88;
    extern M2C_UNK arg_sp84;
    extern M2C_UNK arg_spA4;
    extern M2C_UNK arg_spA0;
    extern M2C_UNK arg_sp98;
    extern M2C_UNK arg_spC4;
    extern M2C_UNK arg_spC0;
    extern M2C_UNK arg_spBC;
    extern M2C_UNK arg_spB0;
    extern M2C_UNK arg_spB4;
    extern M2C_UNK arg_spB8;
    extern M2C_UNK arg_spAC;
    extern M2C_UNK arg_spA8;
    extern M2C_UNK arg_sp94;
    extern M2C_UNK arg_sp90;
u32 fn_80032E6C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, void *arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, M2C_UNK arg_sp2C, M2C_UNK arg_sp30, f32 arg_sp80, f32 arg_sp9C, f32 arg_spD0, f32 arg_spEC, s32 arg_spF8) {
    M2C_UNK *var_r0;
    M2C_UNK *var_r21;
    u32 temp_r0;
    M2C_UNK *var_r4;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 var_f0;
    f32 var_f7;
    s16 temp_r0_3;
    s16 temp_r3_5;
    s16 temp_r8;
    s32 temp_r0_2;
    s32 temp_r26_2;
    s32 temp_r4;
    s32 var_r21_2;
    s32 var_r27;
    s32 var_r28;
    M2C_UNK *var_r29;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u8 temp_r26;
    void *temp_r3_4;
    u8 *var_r30;

    u8 *sp;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x1C0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    var_r4 = &lbl_8020A368;
    temp_r26 = M2C_FIELD(arg0, u8 *, 0xE6);
    var_r27 = 0;
    var_r28 = 0;
    var_r29 = &lbl_802B27B0;
    var_r30 = (u8 *)&lbl_8020A368 + 0x60;
    do {
        temp_r3 = M2C_FIELD(var_r29, u32 *, 0);
        if ((temp_r3 != 0U) && ((u8) M2C_FIELD(var_r29, u8 *, 0x12) == temp_r26)) {
            if (var_r27 == 0) {
                /* add `extern f32 fn_80025BE4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r3_2 = fn_80025BE4((s32) temp_r3, (s32) var_r4, ((s32)0));
                if (temp_r3_2 != 0) {
                    var_r0 = (int *) (temp_r3_2 + 0x40);
                } else {
                    var_r0 = NULL;
                }
                var_r21 = var_r0;
                if (var_r0 == NULL) {
                    var_r21 = &lbl_802A2B50;
                }
                fn_8015D1C4();
                fn_8015EB54((u32) &arg_sp20, (u32) var_r21, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                arg_spD8 = lbl_80387380;
                arg_spE0 = lbl_80387370;
                arg_spE4 = lbl_80387370;
                arg_spD0 = (f32) (s16) arg_sp20;
                arg_spD4 = (f32) (s16) arg_sp24;
                if ((u32) ((fn_80123E80() >> 0x1FU) ^ 1) != 0) {
                    arg_spE8 = lbl_80387384;
                    arg_spEC = lbl_80387388;
                } else if ((s32) lbl_80385D00 == 0) {
                    arg_spE8 = lbl_8038738C;
                    arg_spEC = lbl_80387390;
                } else {
                    arg_spE8 = lbl_80387390;
                    *((s32 *) &arg_spEC) = lbl_80387388;
                }
                arg_sp10 = M2C_FIELD(&lbl_8020A368, f32 *, 0);
                arg_sp14 = M2C_FIELD(&lbl_8020A368, f32 *, 4);
                arg_sp18 = M2C_FIELD(&lbl_8020A368, f32 *, 8);
                arg_sp1C = M2C_FIELD(&lbl_8020A368, f32 *, 0xC);
                arg_spF0 = lbl_80387380;
                arg_spF4 = lbl_80387380;
                arg_spF8 = 0;
                arg_spFC = 5;
                arg_sp100 = arg_sp10;
                arg_sp104 = arg_sp14;
                arg_sp108 = arg_sp18;
                arg_sp10C = arg_sp1C;
                arg_sp110 = 0x01000104;
                if ((u32) ((fn_80123E80() >> 0x1FU) ^ 1) != 0) {
                    arg_sp114 = 0x10003305;
                } else if ((s32) lbl_80385D00 == 0) {
                    arg_sp114 = 0x100030A3;
                } else {
                    arg_sp114 = 0x100030A6;
                }
            }
            temp_r8 = M2C_FIELD(var_r29, s16 *, 8);
            var_f7 = lbl_80387380;
            temp_f2 = lbl_80387398 * (f32) lbl_80385AF4;
            if ((f32) temp_r8 < (temp_f2 * lbl_8038739C)) {
                var_f7 = (lbl_80387394 * (f32) temp_r8) / temp_f2;
            }
            M2C_STRUCT_COPY((s32) &arg_sp2C + 4, (s32) ((u8 *)&lbl_8020A368 + 0xC) + 4, 0x50);
            temp_r4 = var_r28 / 4;
            if (temp_r4 < 4) {
                temp_r3_3 = (u32) temp_r8 >> 0x1FU;
                temp_r0 = (temp_r8 << 0x1D) - temp_r3_3;
                temp_r0_2 = ((temp_r0 << 3) | (temp_r0 >> 0x1DU)) + temp_r3_3;
                if (temp_r0_2 < 4) {
                    if (temp_r0_2 < 2) {
                        goto block_27;
                    }
                    arg_sp100 = lbl_80387380;
                    arg_sp104 = lbl_80387380;
                    arg_sp108 = lbl_80387380;
                    arg_sp10C = lbl_80387380;
                } else if ((temp_r0_2 >= 8) || (temp_r0_2 < 6)) {
block_27:
                    temp_r3_4 = &arg_sp30 + (temp_r4 * 0x10);
                    arg_sp100 = M2C_FIELD(temp_r3_4, f32 *, 0);
                    arg_sp104 = M2C_FIELD(temp_r3_4, f32 *, 4);
                    arg_sp108 = M2C_FIELD(temp_r3_4, f32 *, 8);
                    arg_sp10C = M2C_FIELD(temp_r3_4, f32 *, 0xC);
                } else {
                    arg_sp100 = lbl_80387370;
                    arg_sp104 = lbl_80387370;
                    arg_sp108 = lbl_80387370;
                    arg_sp10C = lbl_80387380;
                }
            } else {
                if (temp_r8 & 1) {
                    var_f0 = lbl_803873A0;
                } else {
                    var_f0 = lbl_803873A4;
                }
                arg_sp104 = var_f0;
            }
            temp_r3_5 = (s16) (arg_sp20 + (f32) (s8) M2C_FIELD(var_r30, u8 *, 0));
            temp_r0_3 = (s16) (arg_sp24 + (f32) (s8) M2C_FIELD(var_r30, u8 *, 1));
            temp_f29 = (lbl_80387380 - var_f7) * lbl_803873B4;
            temp_f30 = -((arg_spEC * lbl_80385CEC) + temp_f29);
            temp_f29_2 = (arg_spEC * lbl_80385CE8) + temp_f29;
            arg_sp10C = (var_f7 * lbl_803873AC) + lbl_803873A8;
            var_r21_2 = 0;
            arg_spF8 = (s32) (lbl_803873B0 * var_f7);
            do {
                arg_spD0 = (temp_f29_2 * fn_8015F068(arg_spF8)) + (f32) temp_r3_5;
                arg_spD4 = (temp_f30 * fn_8015EFD0(arg_spF8)) + (f32) temp_r0_3;
                fn_8016F89C((u32) &arg_spD0);
                var_r21_2 += 1;
                arg_spF8 += 0x4000;
            } while (var_r21_2 < 4);
            temp_f2_2 = arg_sp20 + (f32) (s8) M2C_FIELD(var_r30, u8 *, 0);
            var_r4 = (M2C_UNK *) (u32) (u64) fn_800372E0((u32) M2C_FIELD(arg0, u8 *, 0xE6), (u32) (s32) temp_f2_2, (u32) (s32) (arg_sp24 + (f32) (s8) M2C_FIELD(var_r30, u8 *, 1)), 0xEU, 0U, 0U, M2C_BITWISE(f32, (s32) temp_f2_2), temp_f2_2, (f32) lbl_80387378, arg_sp20);
            if (var_r27 < 4) {
                var_r30 += 2;
                var_r27 += 1;
            }
        }
        var_r28 += 1;
        var_r29 += 0x14;
    } while (var_r28 < 0x10);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x168) == 0) {
        if ((s8) M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r26 * 0x48)), u8 *, 0x14) == 0) {
            *((u8 *)&lbl_80226790 + (temp_r26 * 4)) = lbl_80387370;
            return (u32) &lbl_80226790;
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
            arg_spC4 = 0x1000330F;
            arg_sp98 = lbl_803873B8;
            arg_sp9C = lbl_80387384;
        } else {
            arg_spC4 = 0x1000330E;
            arg_sp98 = lbl_803873BC;
            arg_sp9C = lbl_8038738C;
        }
        arg_spA0 = lbl_80387380;
        arg_spA4 = lbl_80387380;
        arg_sp80 = (lbl_803873C0 * lbl_80385CE8) + lbl_80385CF0;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 2) {
                arg_sp84 = (arg_sp9C * lbl_80387380 * lbl_803873AC) + lbl_803873C4;
            } else {
                arg_sp84 = (lbl_80385CEC * ((arg_sp9C * lbl_80387380 * lbl_803873AC) + lbl_803873C4)) + lbl_80385CF4;
            }
        } else {
            arg_sp84 = (lbl_80385CEC * ((arg_sp9C * lbl_80387380 * lbl_803873AC) + lbl_803873C4)) + lbl_80385CF4;
        }
        temp_r26_2 = temp_r26 * 4;
        temp_f2_3 = *((u8 *)&lbl_80226790 + temp_r26_2);
        arg_sp88 = lbl_80387380;
        arg_sp90 = lbl_80387370;
        arg_sp94 = lbl_80387370;
        arg_spA8 = 0;
        arg_spAC = 0;
        arg_spB8 = lbl_80387380;
        arg_spB4 = lbl_80387380;
        arg_spB0 = lbl_80387380;
        if (temp_f2_3 > lbl_80387380) {
            arg_spBC = lbl_80387380 - (temp_f2_3 - lbl_80387380);
        } else {
            arg_spBC = temp_f2_3;
        }
        arg_spC0 = 0x01020004;
        fn_8016F89C((u32) &arg_sp80);
        if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
            *((u8 *)&lbl_80226790 + temp_r26_2) = (lbl_803873C8 * lbl_80385B08) + *((u8 *)&lbl_80226790 + temp_r26_2);
            ((s32)0);
            if (*((u8 *)&lbl_80226790 + temp_r26_2) == lbl_803873C8) {
                *((u8 *)&lbl_80226790 + temp_r26_2) = lbl_80387370;
            }
        }
        /* Duplicate return node #56. Try simplifying control flow for better match */
        return (u32) &lbl_802A2B60;
    }
    return (u32) &lbl_802A2B60;
}
