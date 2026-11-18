#include "types.h"

typedef struct S_auto_fn_80032E6C_text_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    f32 f_00C;
    u8 pad_010[0x4];
    u8 f_014;
    u8 pad_015[0xD1];
    u8 f_0E6;
    u8 pad_0E7[0x61];
    u16 f_148;
    u8 pad_14A[0x9];
    u8 f_153;
} S_auto_fn_80032E6C_text_0;
extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
extern s32 fn_80123E80();
extern void * fn_80025BE4();
extern void fn_800372E0();
extern void fn_8015D1C4();
extern void fn_8015EB54();
extern void fn_8016F89C();
extern const f32 lbl_80387370;
extern const f32 lbl_80387380;
extern const f32 lbl_80387384;
extern const f32 lbl_80387388;
extern const f32 lbl_8038738C;
extern const f32 lbl_80387390;
extern const f32 lbl_80387394;
extern const f32 lbl_80387398;
extern const f32 lbl_8038739C;
extern const f32 lbl_803873A0;
extern const f32 lbl_803873A4;
extern const f32 lbl_803873A8;
extern const f32 lbl_803873AC;
extern const f32 lbl_803873B0;
extern const f32 lbl_803873B4;
extern const f32 lbl_803873B8;
extern const f32 lbl_803873BC;
extern const f32 lbl_803873C0;
extern const f32 lbl_803873C4;
extern const f32 lbl_803873C8;
extern const f64 lbl_80387378;
extern f32 lbl_80385B08;
extern f32 lbl_80385CE8;
extern f32 lbl_80385CEC;
extern f32 lbl_80385CF0;
extern f32 lbl_80385CF4;
extern s32 lbl_80385AF4;
extern s32 lbl_80385D00;
extern u8 lbl_8020A368[];
extern u8 lbl_80226790[];
extern u8 lbl_802A2B50[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B27B0[];

s32 fn_80032E6C(S_auto_fn_80032E6C_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    u8 sp_frame[352] __attribute__((aligned(16)));
#define arg_sp0 (*(f32 *)(sp_frame - 0x20))
#define arg_sp4 (*(f32 *)(sp_frame - 0x1C))
#define arg_sp8 (*(f32 *)(sp_frame - 0x18))
#define arg_spC (*(f32 *)(sp_frame - 0x14))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_sp9C (*(f32 *)(sp_frame + 0x7C))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(s32 *)(sp_frame + 0x88))
#define arg_spAC (*(s32 *)(sp_frame + 0x8C))
#define arg_spB0 (*(f32 *)(sp_frame + 0x90))
#define arg_spB4 (*(f32 *)(sp_frame + 0x94))
#define arg_spB8 (*(f32 *)(sp_frame + 0x98))
#define arg_spBC (*(f32 *)(sp_frame + 0x9C))
#define arg_spC0 (*(s32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(s32 *)(sp_frame + 0xA4))
#define arg_spD0 (*(f32 *)(sp_frame + 0xB0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xB8))
#define arg_spE0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spE4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spE8 (*(f32 *)(sp_frame + 0xC8))
#define arg_spEC (*(f32 *)(sp_frame + 0xCC))
#define arg_spF0 (*(f32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(f32 *)(sp_frame + 0xD4))
#define arg_spF8 (*(s32 *)(sp_frame + 0xD8))
#define arg_spFC (*(s32 *)(sp_frame + 0xDC))
#define arg_sp100 (*(f32 *)(sp_frame + 0xE0))
#define arg_sp104 (*(f32 *)(sp_frame + 0xE4))
#define arg_sp108 (*(f32 *)(sp_frame + 0xE8))
#define arg_sp10C (*(f32 *)(sp_frame + 0xEC))
#define arg_sp110 (*(s32 *)(sp_frame + 0xF0))
#define arg_sp114 (*(s32 *)(sp_frame + 0xF4))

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
    s16 temp_r4;
    s16 temp_r8;
    s32 temp_r0_2;
    s32 temp_r26_2;
    s32 temp_r4_2;
    s32 var_r21_2;
    s32 var_r27;
    s32 var_r28;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r3_3;
    u8 *var_r0;
    u8 *var_r21;
    u8 *var_r29;
    u8 *var_r30;
    u8 temp_r26;
    u8 *temp_r3_2;
    u8 *temp_r3_4;

    temp_r26 = arg0->f_0E6;
    var_r27 = 0;
    var_r28 = 0;
    var_r29 = lbl_802B27B0;
    var_r30 = lbl_8020A368 + 0x60;
    do {
        temp_r3 = M2C_FIELD(var_r29, u32 *, 0);
        if ((temp_r3 != 0) && ((u8) M2C_FIELD(var_r29, u8 *, 0x12) == temp_r26)) {
            if (var_r27 == 0) {
                /* add `extern f32 fn_80025BE4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r3_2 = fn_80025BE4(temp_r3);
                if (temp_r3_2 != NULL) {
                    var_r0 = temp_r3_2 + 0x40;
                } else {
                    var_r0 = NULL;
                }
                var_r21 = var_r0;
                if (var_r0 == NULL) {
                    var_r21 = lbl_802A2B50;
                }
                fn_8015D1C4();
                fn_8015EB54(&arg_sp20, (f32 *) var_r21);
                temp_r4 = (s16) arg_sp20;
                arg_spD8 = lbl_80387380;
                arg_spE0 = lbl_80387370;
                arg_spE4 = lbl_80387370;
                arg_spD0 = (f32) temp_r4;
                arg_spD4 = (f32) (s16) arg_sp24;
                if ((u32) ((fn_80123E80(temp_r4 ^ 0x80000000, (s32) temp_r4) >> 0x1FU) ^ 1) != 0) {
                    arg_spE8 = lbl_80387384;
                    arg_spEC = lbl_80387388;
                } else if ((s32) lbl_80385D00 == 0) {
                    arg_spE8 = lbl_8038738C;
                    arg_spEC = lbl_80387390;
                } else {
                    arg_spE8 = lbl_80387390;
                    arg_spEC = lbl_80387388;
                }
                arg_sp10 = M2C_FIELD(lbl_8020A368, f32 *, 0);
                arg_sp14 = M2C_FIELD(lbl_8020A368, f32 *, 4);
                arg_sp18 = M2C_FIELD(lbl_8020A368, f32 *, 8);
                arg_sp1C = M2C_FIELD(lbl_8020A368, f32 *, 0xC);
                arg_spF0 = lbl_80387380;
                arg_spF4 = lbl_80387380;
                arg_spF8 = 0;
                arg_spFC = 5;
                arg_sp100 = arg_sp10;
                arg_sp104 = arg_sp14;
                arg_sp108 = arg_sp18;
                arg_sp10C = arg_sp1C;
                arg_sp110 = 0x01000104;
                __m2c_bw1 = (M2C_FIELD(lbl_8020A368, f32 *, 0xC));
                __m2c_bw2 = (M2C_FIELD(lbl_8020A368, f32 *, 8));
                if ((u32) ((fn_80123E80((*( s32 *)(void *)&__m2c_bw1), (*( s32 *)(void *)&__m2c_bw2)) >> 0x1FU) ^ 1) != 0) {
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
            M2C_STRUCT_COPY((s32) &arg_sp2C + 4, (s32) (lbl_8020A368 + 0xC) + 4, 0x50);
            temp_r4_2 = var_r28 / 4;
            if (temp_r4_2 < 4) {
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
                    temp_r3_4 = (unsigned char *)(&arg_sp30 + (temp_r4_2 * 0x10));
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
                fn_8016F89C(&arg_spD0);
                var_r21_2 += 1;
                arg_spF8 += 0x4000;
            } while (var_r21_2 < 4);
            temp_f2_2 = arg_sp20 + (f32) (s8) M2C_FIELD(var_r30, u8 *, 0);
            __m2c_bw3 = ((s32) temp_f2_2);
            fn_800372E0((s32) arg0->f_0E6, (s32) temp_f2_2, (s32) (arg_sp24 + (f32) (s8) M2C_FIELD(var_r30, u8 *, 1)), 0xE, 0, 0, (*( f32 *)(void *)&__m2c_bw3), temp_f2_2, (f32) lbl_80387378, arg_sp20);
            if (var_r27 < 4) {
                var_r30 += 2;
                var_r27 += 1;
            }
        }
        var_r28 += 1;
        var_r29 += 0x14;
    } while (var_r28 < 0x10);
    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x168) == 0) {
        if ((s8) M2C_FIELD((lbl_802A2B60 + (temp_r26 * 0x48)), u8 *, 0x14) == 0) {
            *(lbl_80226790 + (temp_r26 * 4)) = lbl_80387370;
            return (s32) lbl_80226790;
        }
        if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13D) == 1) {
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
        if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13D) == 1) {
            if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x153) == 2) {
                arg_sp84 = (arg_sp9C * lbl_80387380 * lbl_803873AC) + lbl_803873C4;
            } else {
                arg_sp84 = (lbl_80385CEC * ((arg_sp9C * lbl_80387380 * lbl_803873AC) + lbl_803873C4)) + lbl_80385CF4;
            }
        } else {
            arg_sp84 = (lbl_80385CEC * ((arg_sp9C * lbl_80387380 * lbl_803873AC) + lbl_803873C4)) + lbl_80385CF4;
        }
        temp_r26_2 = temp_r26 * 4;
        temp_f2_3 = *(lbl_80226790 + temp_r26_2);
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
        fn_8016F89C(&arg_sp80);
        if (!(M2C_FIELD(lbl_802A2B60, u16 *, 0x148) & 1)) {
            *(lbl_80226790 + temp_r26_2) = (lbl_803873C8 * lbl_80385B08) + *(lbl_80226790 + temp_r26_2);
            if (*(lbl_80226790 + temp_r26_2) >= lbl_803873C8) {
                *(lbl_80226790 + temp_r26_2) = lbl_80387370;
            }
        }
        /* Duplicate return node #56. Try simplifying control flow for better match */
        return (s32) lbl_802A2B60;
    }
    return (s32) lbl_802A2B60;
}
