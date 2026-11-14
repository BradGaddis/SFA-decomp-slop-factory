#include "types.h"

extern f32 fn_80020650();                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80225CF8;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern u8 lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B22D0;
extern s32 lbl_80385AF4;
extern f32 lbl_80385AF8;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80385CE8;
extern f32 lbl_80385CEC;
extern M2C_UNK lbl_80385CF0;
extern M2C_UNK lbl_80385CF4;
extern f32 lbl_80385CF8;
extern f32 lbl_80385CFC;
extern const f32 lbl_80387368;
extern const f32 lbl_8038736C;
extern const f32 lbl_80387370;
extern const f64 lbl_80387378;
extern const f32 lbl_80387380;
extern const f32 lbl_80387398;
extern const f32 lbl_8038739C;
extern const f32 lbl_803873AC;
extern f32 lbl_803873CC;
extern f32 lbl_803873D0;
extern f32 lbl_803873D4;
extern const f32 lbl_803873DC;

u32 fn_800335CC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 sp_frame[288] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp8 (*(s32 *)(sp_frame - 0x18))
#define arg_spC (*(s32 *)(sp_frame - 0x14))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp20 (*(u32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(M2C_UNK *)(sp_frame + 0x14))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp6C (*(M2C_UNK *)(sp_frame + 0x4C))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp90 (*(u32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_sp9C (*(f32 *)(sp_frame + 0x7C))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spAC (*(f32 *)(sp_frame + 0x8C))
#define arg_spB0 (*(u8 *)(sp_frame + 0x90))
#define arg_spB4 (*(s32 *)(sp_frame + 0x94))
#define arg_spB8 (*(u16 *)(sp_frame + 0x98))
#define arg_spBC (*(M2C_UNK *)(sp_frame + 0x9C))
#define arg_spC4 (*(M2C_UNK *)(sp_frame + 0xA4))
#define arg_spE0 (*(M2C_UNK *)(sp_frame + 0xC0))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f1;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f2;
    f32 var_f3;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_5;
    s16 temp_r0_9;
    s16 temp_r20_2;
    s16 temp_r21_2;
    s16 temp_r3_6;
    s16 temp_r3_7;
    s16 temp_r5_3;
    s16 var_r0;
    s16 var_r0_3;
    s32 temp_f1_2;
    s32 temp_r31;
    s32 temp_r4_2;
    s32 temp_r4_7;
    s32 temp_ret;
    s32 temp_ret_2;
    u32 temp_r3_5;
    u32 temp_r4_4;
    u32 temp_r5_7;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 var_r20;
    u32 var_r22;
    u32 var_r22_2;
    u32 var_r24;
    u32 var_r30;
    u32 var_r4;
    u32 var_r6;
    u8 temp_r0_10;
    u8 temp_r0_11;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r3;
    u8 temp_r3_9;
    u8 temp_r4;
    u8 temp_r4_5;
    u8 temp_r5;
    u8 var_r0_2;
    u8 var_r23;
    u8 var_r3;
    u8 var_r6_3;
    u8 *temp_r20;
    u8 *temp_r21;
    u8 *temp_r22;
    u8 *temp_r31_2;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_8;
    u8 *temp_r4_3;
    u8 *temp_r4_6;
    u8 *temp_r5_2;
    u8 *temp_r5_4;
    u8 *temp_r5_5;
    u8 *temp_r5_6;
    u8 *temp_r5_8;
    u8 *temp_r5_9;
    u8 *temp_r6;
    u8 *var_r6_2;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    f32 __m2c_bw5;
    f32 __m2c_bw6;
    f32 __m2c_bw7;
    f32 __m2c_bw8;
    f32 __m2c_bw9;
    f32 __m2c_bw10;
    f32 __m2c_bw11;
    f32 __m2c_bw12;
    f32 __m2c_bw13;
    f32 __m2c_bw14;
    f32 __m2c_bw15;
    f32 __m2c_bw16;
    var_r22 = arg4;
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 8) {
        temp_r6 = (u8 *)&lbl_802B22D0 + 0x4E0 + (M2C_FIELD(arg0, u8 *, 0xE6) * 0x50);
        M2C_FIELD(temp_r6, s32 *, 0) = 0;
        M2C_FIELD(temp_r6, s32 *, 4) = 0;
        M2C_FIELD(temp_r6, s16 *, 8) = (s16) (lbl_8038736C * -lbl_80385AF8);
        M2C_FIELD(temp_r6, s16 *, 0xC) = 0;
        M2C_FIELD(temp_r6, s16 *, 0xA) = 0;
        M2C_FIELD(temp_r6, s8 *, 0x12) = 0xFF;
        M2C_FIELD(temp_r6, s8 *, 0x13) = 0;
        return 0U;
    }
    temp_r4 = M2C_FIELD(arg0, u8 *, 0xE6);
    if ((s8) M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r4 * 0x48)), u8 *, 0x12) != 0) {
        return 0U;
    }
    temp_r20 = (u8 *)&lbl_802B22D0 + 0x620;
    M2C_FIELD(&lbl_802B22D0, f32 *, 0x620) = (f32) lbl_803873CC;
    M2C_FIELD(temp_r20, f32 *, 4) = (f32) lbl_803873CC;
    temp_r31 = *((u8 *)&lbl_80225CF8 + (M2C_FIELD(((u8 *)&lbl_802A2B60 + temp_r4), u8 *, 0x143) * 4));
    M2C_FIELD(temp_r20, f32 *, 8) = (f32) lbl_803873CC;
    var_r24 = 0;
    var_r30 = -1U;
    M2C_FIELD(&lbl_802B22D0, f32 *, 0x620) = (f32) (lbl_803873CC + M2C_FIELD(arg3, f32 *, 0));
    M2C_FIELD(temp_r20, f32 *, 4) = (f32) (lbl_803873CC + M2C_FIELD(arg3, f32 *, 4));
    M2C_FIELD(temp_r20, f32 *, 8) = (f32) (lbl_803873CC + M2C_FIELD(arg3, f32 *, 8));
    fn_8015E904(arg1 + 4, temp_r20);
    M2C_FIELD(arg1, void **, 0) = NULL;
    if ((s32) var_r22 >= 0) {
        if ((s32) var_r22 >= 0x81) {
            goto block_6;
        }
    } else {
block_6:
        var_r22 = 0;
    }
    M2C_FIELD(arg1, u8 *, 0x22) = (u8) var_r22;
    temp_r31_2 = (unsigned char *) (temp_r31 + (var_r22 * 4));
    temp_r21 = (u8 *)&lbl_802A3050 + (var_r22 * 0x28);
    fn_80176FD8(&lbl_80385CF0, &lbl_80385CF4, &lbl_80385CF8, &lbl_80385CFC, NULL, NULL);
    var_f3 = lbl_80385CF8;
    var_f2 = var_f3 / lbl_803873D0;
    var_f1 = lbl_80385CFC / lbl_803873D4;
    lbl_80385CE8 = var_f2;
    lbl_80385CEC = var_f1;
    lbl_80385CEC = var_f1 * (var_f2 / var_f1);
    if ((u8) M2C_FIELD(temp_r31_2, u8 *, 0) != 0) {
        fn_8015D1C4();
        fn_8015CDF8();
        fn_8015CE2C();
        if ((u32) ((fn_80123E80() >> 0x1FU) ^ 1) != 0) {
            fn_8015E8DC(&arg_sp6C, temp_r20, ((s32)0));
        } else {
            fn_8015E8DC(&arg_sp6C, temp_r20, (s32) M2C_FIELD(temp_r31_2, u8 *, 3));
        }
        fn_8015E874(&arg_sp6C, &arg_sp6C, (void *) arg2);
        fn_8015E974(&arg_sp5C, &arg_sp6C);
        var_f3 = lbl_803873AC;
        M2C_FIELD(arg1, s16 *, 0x1C) = (s16) (var_f3 + (arg_sp5C / arg_sp68));
        var_f2 = arg_sp60;
        M2C_FIELD(arg1, s16 *, 0x1E) = (s16) (var_f3 + (var_f2 / arg_sp68));
        var_f1 = arg_sp64;
        ((s32)0);
        if (var_f1 == lbl_80387370) {
            var_r0 = 1;
        } else {
            var_r0 = -1;
        }
        M2C_FIELD(arg1, s16 *, 0x20) = var_r0;
        var_r3 = 0;
        if ((s16) M2C_FIELD(arg1, s16 *, 0x20) >= 0) {
            temp_r0 = M2C_FIELD(arg1, s16 *, 0x1C);
            if (temp_r0 >= 0) {
                if (temp_r0 < 0x280) {
                    temp_r0_2 = M2C_FIELD(arg1, s16 *, 0x1E);
                    if (temp_r0_2 >= 0) {
                        if (temp_r0_2 < 0x1E0) {
                            var_r3 = 1;
                        }
                    }
                }
            }
        }
        M2C_FIELD(arg1, u8 *, 0x23) = (u8) (var_r3 != 0);
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        if ((u8) M2C_FIELD(((u8 *)&lbl_802A2B60 + (M2C_FIELD(arg0, u8 *, 0xE6) * 7)), u8 *, 0x126) != 0) {
            var_r0_2 = M2C_FIELD(temp_r31_2, u8 *, 2);
        } else {
            var_r0_2 = M2C_FIELD(temp_r31_2, u8 *, 1);
        }
        var_r23 = var_r0_2;
    } else {
        var_r23 = M2C_FIELD(temp_r31_2, u8 *, 1);
    }
    temp_r0_3 = M2C_FIELD(temp_r31_2, u8 *, 0);
    switch (temp_r0_3) {
    case 1:
        if ((s16) M2C_FIELD(arg1, s16 *, 0x20) >= 0) {
            temp_r3 = M2C_FIELD(arg0, u8 *, 0xE6);
            __m2c_bw1 = (fn_80039250((u32) temp_r3, (u32) M2C_FIELD(arg1, s16 *, 0x1C), (u32) M2C_FIELD(arg1, s16 *, 0x1E), (u32) M2C_FIELD(((u8 *)&lbl_802B22D0 + 0x260 + ((temp_r3 << 5) & 0x1FE0)), s16 *, 0x18), var_r22, var_f1, var_f2, var_f3));
            var_f1 = (*( f32 *)(void *)&__m2c_bw1);
        }
        var_r22_2 = 0;
block_41:
        if ((s16) M2C_FIELD(arg1, s16 *, 0x20) >= 0) {
            arg_sp24 = lbl_80387380;
            if ((s16) var_r23 > 0) {
                arg_sp8 = (int) (&arg_sp80);
                arg_spC = (int) (&arg_sp24);
                ((s32)0);
                arg_sp10 = ((u32) ((s32)0) >> 0x1DU) & 1;
                var_r30 = fn_8003488C(arg0, (u32) temp_r21, (u32) M2C_FIELD(arg1, s16 *, 0x1C), (u32) M2C_FIELD(arg1, s16 *, 0x1E), (u32) var_r23, arg2, arg1 + 0x10, arg1 + 4, (f32) M2C_FIELD(temp_r21, s16 *, 2), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            } else {
                fn_8015E904(arg1 + 4, temp_r20);
                arg_sp80 = M2C_FIELD(arg1, f32 *, 4);
                arg_sp84 = M2C_FIELD(arg1, f32 *, 8);
                arg_sp88 = M2C_FIELD(arg1, f32 *, 0xC);
                arg_sp24 = (f32) M2C_FIELD(temp_r31_2, u8 *, 3);
            }
            temp_r5 = M2C_FIELD(arg0, u8 *, 0xE6);
            if ((u32) (var_r30 + 0x10000) == 0xFFFF) {
                *((u8 *)&lbl_802B22D0 + 0x260 + (temp_r5 << 5)) = -1;
            }
            temp_r4_2 = temp_r5 << 5;
            temp_r3_2 = (u8 *)&lbl_802B22D0 + 0x260;
            if (var_r30 != (u32) *(temp_r3_2 + temp_r4_2)) {
                *(temp_r3_2 + temp_r4_2) = var_r30;
                M2C_FIELD((temp_r3_2 + temp_r4_2), s16 *, 8) = 0x1000;
            } else {
                temp_r4_3 = temp_r3_2 + temp_r4_2;
                if ((s16) M2C_FIELD(temp_r4_3, s16 *, 8) > 0) {
                    M2C_FIELD(temp_r4_3, s16 *, 8) = (s16) (M2C_FIELD(temp_r4_3, s16 *, 8) - lbl_80385AFC);
                    if ((s16) M2C_FIELD(temp_r4_3, s16 *, 8) < 0) {
                        M2C_FIELD(temp_r4_3, s16 *, 8) = 0;
                    }
                }
            }
            fn_8015D1C4();
            fn_8015CDF8();
            fn_8015CE2C();
            fn_8015E8DC(&arg_sp50, &arg_sp80, ((s32)0));
            fn_8015E874(&arg_sp50, &arg_sp50, (void *) arg2);
            fn_8015E974(&arg_sp40, &arg_sp50);
            temp_f1 = lbl_803873AC + (arg_sp40 / arg_sp4C);
            temp_f1_2 = (s32) temp_f1;
            if ((u32) (var_r30 + 0x10000) == 0xFFFF) {
                __m2c_bw2 = (fn_800372E0((u32) M2C_FIELD(arg0, u8 *, 0xE6), (u32) M2C_FIELD(arg1, s16 *, 0x1C), (u32) M2C_FIELD(arg1, s16 *, 0x1E), 0xFU, (u32) temp_r31_2, 0U, (*( f32 *)(void *)&(temp_f1_2)), lbl_803873AC, arg_sp4C, ((s32)0)));
                var_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
            } else {
                __m2c_bw3 = (fn_800372E0((u32) M2C_FIELD(arg0, u8 *, 0xE6), (u32) (s32) temp_f1, (u32) (s32) (lbl_803873AC + (arg_sp44 / arg_sp4C)), 0xFU, (u32) temp_r31_2, 1U, (*( f32 *)(void *)&(temp_f1_2)), lbl_803873AC, arg_sp4C, ((s32)0)));
                var_f1_2 = (*( f32 *)(void *)&__m2c_bw3);
            }
            __m2c_bw4 = (fn_800372E0((u32) M2C_FIELD(arg0, u8 *, 0xE6), (u32) M2C_FIELD(arg1, s16 *, 0x1C), (u32) M2C_FIELD(arg1, s16 *, 0x1E), var_r22_2, (u32) temp_r31_2, (u32) (s16) ((u32) ((-1 - var_r30) | (var_r30 + 1)) >> 0x1FU), var_f1_2, ((s32)0), ((s32)0), ((s32)0)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw4);
        }
        temp_r0_4 = M2C_FIELD(arg0, u8 *, 0xE6);
        if ((s32) temp_r0_4 >= 0) {
            if ((s32) temp_r0_4 < 4) {
                var_f1 = lbl_8038736C;
                temp_r5_2 = (u8 *)&lbl_802B22D0 + 0x4E0 + (temp_r0_4 * 0x50);
                M2C_FIELD(temp_r5_2, s32 *, 0) = 0;
                temp_f0 = var_f1 * -lbl_80385AF8;
                M2C_FIELD(temp_r5_2, s32 *, 4) = 0;
                M2C_FIELD(temp_r5_2, s16 *, 8) = (s16) temp_f0;
                M2C_FIELD(temp_r5_2, s16 *, 0xC) = 0;
                M2C_FIELD(temp_r5_2, s16 *, 0xA) = 0;
                M2C_FIELD(temp_r5_2, s8 *, 0x12) = 0xFF;
                M2C_FIELD(temp_r5_2, s8 *, 0x13) = 0;
                M2C_FIELD(temp_r5_2, s32 *, 0x14) = 0;
                M2C_FIELD(temp_r5_2, s32 *, 0x18) = 0;
                M2C_FIELD(temp_r5_2, s16 *, 0x1C) = (s16) temp_f0;
                M2C_FIELD(temp_r5_2, s16 *, 0x20) = 0;
                M2C_FIELD(temp_r5_2, s16 *, 0x1E) = 0;
                M2C_FIELD(temp_r5_2, s8 *, 0x26) = 0xFF;
                M2C_FIELD(temp_r5_2, s8 *, 0x27) = 0;
                M2C_FIELD(temp_r5_2, s32 *, 0x28) = 0;
                M2C_FIELD(temp_r5_2, s32 *, 0x2C) = 0;
                M2C_FIELD(temp_r5_2, s16 *, 0x30) = (s16) temp_f0;
                M2C_FIELD(temp_r5_2, s16 *, 0x34) = 0;
                M2C_FIELD(temp_r5_2, s16 *, 0x32) = 0;
                M2C_FIELD(temp_r5_2, s8 *, 0x3A) = 0xFF;
                M2C_FIELD(temp_r5_2, s8 *, 0x3B) = 0;
                M2C_FIELD(temp_r5_2, s32 *, 0x3C) = 0;
                M2C_FIELD(temp_r5_2, s32 *, 0x40) = 0;
                M2C_FIELD(temp_r5_2, s16 *, 0x44) = (s16) temp_f0;
                M2C_FIELD(temp_r5_2, s16 *, 0x48) = 0;
                M2C_FIELD(temp_r5_2, s16 *, 0x46) = 0;
                M2C_FIELD(temp_r5_2, s8 *, 0x4E) = 0xFF;
                M2C_FIELD(temp_r5_2, s8 *, 0x4F) = 0;
            }
        }
        break;
    case 10:
        var_r22_2 = 9;
        if ((u8) M2C_FIELD(arg0, u8 *, 4) == 5) {
            if ((s8) M2C_FIELD(arg0, u8 *, 0x10C) != 0) {
                var_f1 = (f32) lbl_80387378;
                temp_r3_3 = (u8 *)&lbl_802B22D0 + 0x260 + (M2C_FIELD(arg0, u8 *, 0xE6) << 5);
                M2C_FIELD(temp_r3_3, s32 *, 0xC) = (s32) ((lbl_803873DC * lbl_80385B00) + (f32) M2C_FIELD(temp_r3_3, s32 *, 0xC));
            }
        }
        goto block_41;
    case 13:
        var_r22_2 = 0xC;
        goto block_41;
    case 2:
        temp_ret = fn_80123E80();
        var_f1 = (*( f32 *)(void *)&(temp_ret));
        if ((u32) ((temp_ret >> 0x1FU) ^ 1) != 0) {
            var_r22_2 = 0x13;
            var_r23 = 0;
        } else {
            var_r22_2 = 1;
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                var_r23 = 0x23;
            }
        }
        goto block_41;
    case 4:
        var_r22_2 = 3;
        goto block_41;
    case 3:
        if ((s16) M2C_FIELD(arg1, s16 *, 0x20) >= 0) {
            temp_ret_2 = fn_80123E80();
            if ((u32) ((temp_ret_2 >> 0x1FU) ^ 1) != 0) {
                var_r6 = 0x14;
            } else {
                var_r6 = 2;
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                    var_r23 = 0x23;
                }
            }
            __m2c_bw5 = (fn_800372E0((u32) M2C_FIELD(arg0, u8 *, 0xE6), (u32) M2C_FIELD(arg1, s16 *, 0x1C), (u32) M2C_FIELD(arg1, s16 *, 0x1E), var_r6, (u32) temp_r31_2, 0U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw5);
        }
block_71:
        temp_r22 = (u8 *)&lbl_802B22D0 + 0x4E0 + (M2C_FIELD(arg0, u8 *, 0xE6) * 0x50);
        M2C_FIELD(temp_r22, s16 *, 8) = (s16) (M2C_FIELD(temp_r22, s16 *, 8) + 1);
        if ((s16) M2C_FIELD(temp_r22, s16 *, 8) > 0xFF) {
            var_f1 = lbl_8038739C;
            M2C_FIELD(temp_r22, s16 *, 8) = (s16) ((lbl_80387398 * (f32) lbl_80385AF4 * var_f1) + lbl_80387380);
        }
        temp_r3_4 = M2C_FIELD(temp_r22, void **, 0);
        if (temp_r3_4 == NULL) {
            if ((s8) M2C_FIELD(arg1, u8 *, 0x23) != 0) {
                temp_ret_3 = fn_80034E84(arg0, (u32) temp_r22, (u32) M2C_FIELD(arg1, s16 *, 0x1C), (u32) M2C_FIELD(arg1, s16 *, 0x1E), arg2, (u32) var_r23, (f32) M2C_FIELD(temp_r21, s16 *, 2), ((s32)0));
                var_f1 = (*( f32 *)(void *)&(temp_ret_3));
                var_r24 = temp_ret_3;
            }
        } else if ((s16) M2C_FIELD(temp_r22, s16 *, 8) < 0) {
            if ((s8) M2C_FIELD(arg1, u8 *, 0x23) != 0) {
                temp_r4_4 = M2C_FIELD(temp_r3_4, u32 *, 0);
                temp_f31 = (f32) M2C_FIELD(temp_r21, s16 *, 2);
                temp_r21_2 = M2C_FIELD(arg1, s16 *, 0x1E);
                temp_r20_2 = M2C_FIELD(arg1, s16 *, 0x1C);
                if (temp_r4_4 == (u32) M2C_FIELD(temp_r22, u32 *, 4)) {
                    temp_r3_5 = fn_80025BE4((s32) temp_r3_4, (s32) temp_r4_4, ((s32)0));
                    if (temp_r3_5 != 0) {
                        var_r6_2 = (unsigned char *) (temp_r3_5 + 0x40);
                    } else {
                        var_r6_2 = NULL;
                    }
                    if (var_r6_2 != NULL) {
                        arg_sp28 = M2C_FIELD(var_r6_2, f32 *, 0);
                        arg_sp2C = M2C_FIELD(var_r6_2, f32 *, 4);
                        arg_sp30 = M2C_FIELD(var_r6_2, f32 *, 8);
                        fn_8015E8A8(&arg_sp34, &arg_sp28, (void *) arg2);
                        __m2c_bw6 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                        if (!((*( f32 *)(void *)&__m2c_bw6) > temp_f31)) {
                            fn_8002045C((s32) &arg_sp28, (s32) &arg_sp28);
                            temp_r0_5 = (s16) var_r23 * 2;
                            temp_r5_3 = -temp_r0_5;
                            temp_f4 = arg_sp28 + lbl_803873AC;
                            temp_f3 = arg_sp2C + lbl_803873AC;
                            arg_sp28 = temp_f4;
                            arg_sp2C = temp_f3;
                            M2C_FIELD(temp_r22, s16 *, 0xA) = (s16) (temp_f4 - (f32) temp_r20_2);
                            M2C_FIELD(temp_r22, s16 *, 0xC) = (s16) (temp_f3 - (f32) temp_r21_2);
                            temp_r3_6 = M2C_FIELD(temp_r22, s16 *, 0xA);
                            if (temp_r3_6 >= temp_r5_3) {
                                if (temp_r3_6 <= temp_r0_5) {
                                    temp_r3_7 = M2C_FIELD(temp_r22, s16 *, 0xC);
                                    if (temp_r3_7 >= temp_r5_3) {
                                        if (temp_r3_7 <= temp_r0_5) {
                                            var_f1 = arg_sp30;
                                            if (!(var_f1 < lbl_80387370)) {
                                                var_r4 = 1;
                                            } else {
                                                goto block_90;
                                            }
                                        } else {
                                            goto block_90;
                                        }
                                    } else {
                                        goto block_90;
                                    }
                                } else {
                                    goto block_90;
                                }
                            } else {
                                goto block_90;
                            }
                        } else {
                            goto block_90;
                        }
                    } else {
                        goto block_90;
                    }
                } else {
block_90:
                    var_r4 = 0;
                    M2C_FIELD(temp_r22, void **, 0) = NULL;
                    var_f1 = lbl_8038736C;
                    M2C_FIELD(temp_r22, u32 *, 4) = 0U;
                    M2C_FIELD(temp_r22, s16 *, 8) = (s16) (var_f1 * -lbl_80385AF8);
                    M2C_FIELD(temp_r22, s16 *, 0xC) = 0;
                    M2C_FIELD(temp_r22, s16 *, 0xA) = 0;
                    M2C_FIELD(temp_r22, s8 *, 0x12) = 0xFF;
                    M2C_FIELD(temp_r22, s8 *, 0x13) = 0;
                }
                var_r24 = var_r4;
            }
        } else {
            temp_ret_4 = fn_8003536C(arg0, (u32) temp_r22, arg2, (f32) M2C_FIELD(temp_r21, s16 *, 2));
            var_f1 = (*( f32 *)(void *)&(temp_ret_4));
            var_r24 = temp_ret_4;
            M2C_FIELD(arg1, void **, 0) = (void *) M2C_FIELD(temp_r22, void **, 0);
            var_r30 = M2C_FIELD(temp_r22, u32 *, 4);
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
            temp_r3_8 = M2C_FIELD(temp_r22, void **, 0);
            if (temp_r3_8 != NULL) {
                if (M2C_FIELD(temp_r3_8, u8 *, 5) & 8) {
                    temp_r4_5 = M2C_FIELD(temp_r3_8, u8 *, 0xE6);
                    if (temp_r4_5 < 4U) {
                        if (lbl_802A2E54 & 1) {
                            var_r0_3 = M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r4_5 * 0x48)), s16 *, 0x18);
                        } else {
                            var_r0_3 = M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r4_5 * 0x48)), s16 *, 0x1C);
                        }
                        if (var_r0_3 <= 0) {
                            M2C_FIELD(temp_r22, void **, 0) = NULL;
                            var_f1 = lbl_8038736C;
                            M2C_FIELD(temp_r22, u32 *, 4) = 0U;
                            M2C_FIELD(temp_r22, s16 *, 8) = (s16) (var_f1 * -lbl_80385AF8);
                            M2C_FIELD(temp_r22, s16 *, 0xC) = 0;
                            M2C_FIELD(temp_r22, s16 *, 0xA) = 0;
                            M2C_FIELD(temp_r22, s8 *, 0x12) = 0xFF;
                            M2C_FIELD(temp_r22, s8 *, 0x13) = 0;
                            M2C_FIELD(arg1, void **, 0) = (void *) M2C_FIELD(temp_r22, void **, 0);
                            var_r30 = M2C_FIELD(temp_r22, u32 *, 4);
                        }
                    }
                }
            }
        }
        arg_sp20 = 0xDU;
        if ((void *) M2C_FIELD(temp_r22, void **, 0) == NULL) {
            M2C_FIELD(temp_r22, s16 *, 0xE) = (s16) M2C_FIELD(arg1, s16 *, 0x1C);
            M2C_FIELD(temp_r22, s16 *, 0x10) = (s16) M2C_FIELD(arg1, s16 *, 0x1E);
        } else {
            arg_sp20 = 0xEU;
        }
        if ((s16) M2C_FIELD(arg1, s16 *, 0x20) >= 0) {
            __m2c_bw7 = (fn_800372E0((u32) M2C_FIELD(arg0, u8 *, 0xE6), (u32) M2C_FIELD(temp_r22, s16 *, 0xE), (u32) M2C_FIELD(temp_r22, s16 *, 0x10), arg_sp20, 0U, 0U, var_f1, ((s32)0), ((s32)0), ((s32)0)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw7);
        }
        break;
    case 5:
        if ((s16) M2C_FIELD(arg1, s16 *, 0x20) >= 0) {
            __m2c_bw8 = (fn_800372E0((u32) M2C_FIELD(arg0, u8 *, 0xE6), (u32) M2C_FIELD(arg1, s16 *, 0x1C), (u32) M2C_FIELD(arg1, s16 *, 0x1E), 4U, (u32) temp_r31_2, 0U, var_f1, var_f2, var_f3, ((s32)0)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw8);
        }
        goto block_71;
    case 8:
        if ((s16) M2C_FIELD(arg1, s16 *, 0x20) >= 0) {
            __m2c_bw9 = (fn_800372E0((u32) M2C_FIELD(arg0, u8 *, 0xE6), (u32) M2C_FIELD(arg1, s16 *, 0x1C), (u32) M2C_FIELD(arg1, s16 *, 0x1E), 7U, (u32) temp_r31_2, 0U, var_f1, var_f2, var_f3, ((s32)0)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw9);
        }
        goto block_71;
    case 9:
        if ((s16) M2C_FIELD(arg1, s16 *, 0x20) >= 0) {
            __m2c_bw10 = (fn_800372E0((u32) M2C_FIELD(arg0, u8 *, 0xE6), (u32) M2C_FIELD(arg1, s16 *, 0x1C), (u32) M2C_FIELD(arg1, s16 *, 0x1E), 8U, (u32) temp_r31_2, 0U, var_f1, var_f2, var_f3, ((s32)0)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw10);
        }
        goto block_71;
    case 7:
        if ((s16) M2C_FIELD(arg1, s16 *, 0x20) >= 0) {
            __m2c_bw11 = (fn_800372E0((u32) M2C_FIELD(arg0, u8 *, 0xE6), (u32) M2C_FIELD(arg1, s16 *, 0x1C), (u32) M2C_FIELD(arg1, s16 *, 0x1E), 6U, (u32) temp_r31_2, 0U, var_f1, var_f2, var_f3, ((s32)0)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw11);
        }
        temp_r0_6 = M2C_FIELD(arg0, u8 *, 0xE6);
        if ((s32) temp_r0_6 >= 0) {
            if ((s32) temp_r0_6 < 4) {
                var_f1 = lbl_8038736C;
                temp_r5_4 = (u8 *)&lbl_802B22D0 + 0x4E0 + (temp_r0_6 * 0x50);
                M2C_FIELD(temp_r5_4, s32 *, 0) = 0;
                temp_f0_2 = var_f1 * -lbl_80385AF8;
                M2C_FIELD(temp_r5_4, s32 *, 4) = 0;
                M2C_FIELD(temp_r5_4, s16 *, 8) = (s16) temp_f0_2;
                M2C_FIELD(temp_r5_4, s16 *, 0xC) = 0;
                M2C_FIELD(temp_r5_4, s16 *, 0xA) = 0;
                M2C_FIELD(temp_r5_4, s8 *, 0x12) = 0xFF;
                M2C_FIELD(temp_r5_4, s8 *, 0x13) = 0;
                M2C_FIELD(temp_r5_4, s32 *, 0x14) = 0;
                M2C_FIELD(temp_r5_4, s32 *, 0x18) = 0;
                M2C_FIELD(temp_r5_4, s16 *, 0x1C) = (s16) temp_f0_2;
                M2C_FIELD(temp_r5_4, s16 *, 0x20) = 0;
                M2C_FIELD(temp_r5_4, s16 *, 0x1E) = 0;
                M2C_FIELD(temp_r5_4, s8 *, 0x26) = 0xFF;
                M2C_FIELD(temp_r5_4, s8 *, 0x27) = 0;
                M2C_FIELD(temp_r5_4, s32 *, 0x28) = 0;
                M2C_FIELD(temp_r5_4, s32 *, 0x2C) = 0;
                M2C_FIELD(temp_r5_4, s16 *, 0x30) = (s16) temp_f0_2;
                M2C_FIELD(temp_r5_4, s16 *, 0x34) = 0;
                M2C_FIELD(temp_r5_4, s16 *, 0x32) = 0;
                M2C_FIELD(temp_r5_4, s8 *, 0x3A) = 0xFF;
                M2C_FIELD(temp_r5_4, s8 *, 0x3B) = 0;
                M2C_FIELD(temp_r5_4, s32 *, 0x3C) = 0;
                M2C_FIELD(temp_r5_4, s32 *, 0x40) = 0;
                M2C_FIELD(temp_r5_4, s16 *, 0x44) = (s16) temp_f0_2;
                M2C_FIELD(temp_r5_4, s16 *, 0x48) = 0;
                M2C_FIELD(temp_r5_4, s16 *, 0x46) = 0;
                M2C_FIELD(temp_r5_4, s8 *, 0x4E) = 0xFF;
                M2C_FIELD(temp_r5_4, s8 *, 0x4F) = 0;
            }
        }
        break;
    case 11:
        if ((s16) M2C_FIELD(arg1, s16 *, 0x20) >= 0) {
            __m2c_bw12 = (fn_800372E0((u32) M2C_FIELD(arg0, u8 *, 0xE6), (u32) M2C_FIELD(arg1, s16 *, 0x1C), (u32) M2C_FIELD(arg1, s16 *, 0x1E), 0xAU, (u32) temp_r31_2, 0U, var_f1, var_f2, var_f3, ((s32)0)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw12);
        }
        temp_r0_7 = M2C_FIELD(arg0, u8 *, 0xE6);
        if ((s32) temp_r0_7 >= 0) {
            if ((s32) temp_r0_7 < 4) {
                var_f1 = lbl_8038736C;
                temp_r5_5 = (u8 *)&lbl_802B22D0 + 0x4E0 + (temp_r0_7 * 0x50);
                M2C_FIELD(temp_r5_5, s32 *, 0) = 0;
                temp_f0_3 = var_f1 * -lbl_80385AF8;
                M2C_FIELD(temp_r5_5, s32 *, 4) = 0;
                M2C_FIELD(temp_r5_5, s16 *, 8) = (s16) temp_f0_3;
                M2C_FIELD(temp_r5_5, s16 *, 0xC) = 0;
                M2C_FIELD(temp_r5_5, s16 *, 0xA) = 0;
                M2C_FIELD(temp_r5_5, s8 *, 0x12) = 0xFF;
                M2C_FIELD(temp_r5_5, s8 *, 0x13) = 0;
                M2C_FIELD(temp_r5_5, s32 *, 0x14) = 0;
                M2C_FIELD(temp_r5_5, s32 *, 0x18) = 0;
                M2C_FIELD(temp_r5_5, s16 *, 0x1C) = (s16) temp_f0_3;
                M2C_FIELD(temp_r5_5, s16 *, 0x20) = 0;
                M2C_FIELD(temp_r5_5, s16 *, 0x1E) = 0;
                M2C_FIELD(temp_r5_5, s8 *, 0x26) = 0xFF;
                M2C_FIELD(temp_r5_5, s8 *, 0x27) = 0;
                M2C_FIELD(temp_r5_5, s32 *, 0x28) = 0;
                M2C_FIELD(temp_r5_5, s32 *, 0x2C) = 0;
                M2C_FIELD(temp_r5_5, s16 *, 0x30) = (s16) temp_f0_3;
                M2C_FIELD(temp_r5_5, s16 *, 0x34) = 0;
                M2C_FIELD(temp_r5_5, s16 *, 0x32) = 0;
                M2C_FIELD(temp_r5_5, s8 *, 0x3A) = 0xFF;
                M2C_FIELD(temp_r5_5, s8 *, 0x3B) = 0;
                M2C_FIELD(temp_r5_5, s32 *, 0x3C) = 0;
                M2C_FIELD(temp_r5_5, s32 *, 0x40) = 0;
                M2C_FIELD(temp_r5_5, s16 *, 0x44) = (s16) temp_f0_3;
                M2C_FIELD(temp_r5_5, s16 *, 0x48) = 0;
                M2C_FIELD(temp_r5_5, s16 *, 0x46) = 0;
                M2C_FIELD(temp_r5_5, s8 *, 0x4E) = 0xFF;
                M2C_FIELD(temp_r5_5, s8 *, 0x4F) = 0;
            }
        }
        break;
    case 12:
        if ((s16) M2C_FIELD(arg1, s16 *, 0x20) >= 0) {
            __m2c_bw13 = (fn_800372E0((u32) M2C_FIELD(arg0, u8 *, 0xE6), (u32) M2C_FIELD(arg1, s16 *, 0x1C), (u32) M2C_FIELD(arg1, s16 *, 0x1E), 0xBU, (u32) temp_r31_2, 0U, var_f1, var_f2, var_f3, ((s32)0)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw13);
        }
        temp_r0_8 = M2C_FIELD(arg0, u8 *, 0xE6);
        if ((s32) temp_r0_8 >= 0) {
            if ((s32) temp_r0_8 < 4) {
                var_f1 = lbl_8038736C;
                temp_r5_6 = (u8 *)&lbl_802B22D0 + 0x4E0 + (temp_r0_8 * 0x50);
                M2C_FIELD(temp_r5_6, s32 *, 0) = 0;
                temp_f0_4 = var_f1 * -lbl_80385AF8;
                M2C_FIELD(temp_r5_6, s32 *, 4) = 0;
                M2C_FIELD(temp_r5_6, s16 *, 8) = (s16) temp_f0_4;
                M2C_FIELD(temp_r5_6, s16 *, 0xC) = 0;
                M2C_FIELD(temp_r5_6, s16 *, 0xA) = 0;
                M2C_FIELD(temp_r5_6, s8 *, 0x12) = 0xFF;
                M2C_FIELD(temp_r5_6, s8 *, 0x13) = 0;
                M2C_FIELD(temp_r5_6, s32 *, 0x14) = 0;
                M2C_FIELD(temp_r5_6, s32 *, 0x18) = 0;
                M2C_FIELD(temp_r5_6, s16 *, 0x1C) = (s16) temp_f0_4;
                M2C_FIELD(temp_r5_6, s16 *, 0x20) = 0;
                M2C_FIELD(temp_r5_6, s16 *, 0x1E) = 0;
                M2C_FIELD(temp_r5_6, s8 *, 0x26) = 0xFF;
                M2C_FIELD(temp_r5_6, s8 *, 0x27) = 0;
                M2C_FIELD(temp_r5_6, s32 *, 0x28) = 0;
                M2C_FIELD(temp_r5_6, s32 *, 0x2C) = 0;
                M2C_FIELD(temp_r5_6, s16 *, 0x30) = (s16) temp_f0_4;
                M2C_FIELD(temp_r5_6, s16 *, 0x34) = 0;
                M2C_FIELD(temp_r5_6, s16 *, 0x32) = 0;
                M2C_FIELD(temp_r5_6, s8 *, 0x3A) = 0xFF;
                M2C_FIELD(temp_r5_6, s8 *, 0x3B) = 0;
                M2C_FIELD(temp_r5_6, s32 *, 0x3C) = 0;
                M2C_FIELD(temp_r5_6, s32 *, 0x40) = 0;
                M2C_FIELD(temp_r5_6, s16 *, 0x44) = (s16) temp_f0_4;
                M2C_FIELD(temp_r5_6, s16 *, 0x48) = 0;
                M2C_FIELD(temp_r5_6, s16 *, 0x46) = 0;
                M2C_FIELD(temp_r5_6, s8 *, 0x4E) = 0xFF;
                M2C_FIELD(temp_r5_6, s8 *, 0x4F) = 0;
            }
        }
        break;
    case 6:
        temp_r3_9 = M2C_FIELD(arg0, u8 *, 0xE6);
        temp_r4_6 = (u8 *)&lbl_802A2B60 + (temp_r3_9 * 0x48);
        if ((s8) M2C_FIELD(temp_r4_6, u8 *, 0x11) != 0) {
            temp_r5_7 = fn_8001F194(5U, (u32) temp_r4_6);
            if (arg0 != 0) {
                if (M2C_FIELD(arg0, u8 *, 5) & 8) {
                    var_r6_3 = M2C_FIELD(arg0, u8 *, 0xE6);
                } else {
                    goto block_126;
                }
            } else {
block_126:
                var_r6_3 = 6;
            }
            arg_spB8 = 5;
            arg_spB8 = var_r6_3;
            arg_spB0 = 3;
            arg_spAC = (f32) M2C_FIELD(temp_r5_7, s16 *, 0xC) / lbl_80387368;
            temp_r0_9 = M2C_FIELD(temp_r5_7, s16 *, 0x1A);
            temp_r4_7 = ~(temp_r0_9 | temp_r0_9) & 0x7F0;
            arg_spB4 = temp_r4_7;
            if ((u16) var_r6_3 < 4U) {
                arg_spB4 = temp_r4_7 & ~(1 << (u16) var_r6_3);
            }
            arg_sp90 = arg0;
            arg_sp94 = M2C_FIELD(arg2, f32 *, 0);
            arg_sp98 = M2C_FIELD(arg2, f32 *, 4);
            arg_sp9C = M2C_FIELD(arg2, f32 *, 8);
            fn_8015E8DC(&arg_spA0, arg1 + 4, (s32) M2C_FIELD(temp_r5_7, s16 *, 2));
            temp_f1_3 = arg_spA8;
            temp_f2 = arg_spA4 + arg_sp98;
            arg_spA0 += arg_sp94;
            arg_spA4 = temp_f2;
            arg_spA8 = temp_f1_3 + arg_sp9C;
            temp_ret_5 = fn_80025624((u32) &arg_sp90, (u32) &arg_spBC, temp_f1_3, temp_f2);
            var_f1 = (*( f32 *)(void *)&(temp_ret_5));
            var_r20 = temp_ret_5;
            if (var_r20 != 0) {
                __m2c_bw14 = (fn_80061F84((u32) &arg_sp94, arg1 + 4, (u32) &arg_spE0, var_r20, 0x10U, lbl_8038736C, fn_80020650(&arg_spC4, &arg_sp94), ((s32)0), ((s32)0), ((s32)0)));
                var_f1 = (*( f32 *)(void *)&__m2c_bw14);
                ((s32)0);
                if (var_f1 == lbl_80387370) {
                    var_r20 = 0;
                }
            }
            if (var_r20 != 0) {
                var_r30 = M2C_FIELD(var_r20, M2C_UNK *, 0);
            } else {
                var_r30 = -1U;
            }
        } else if ((s16) M2C_FIELD(arg1, s16 *, 0x20) >= 0) {
            __m2c_bw15 = (fn_800372E0((u32) temp_r3_9, (u32) M2C_FIELD(arg1, s16 *, 0x1C), (u32) M2C_FIELD(arg1, s16 *, 0x1E), 5U, (u32) temp_r31_2, 0U, var_f1, var_f2, var_f3, ((s32)0)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw15);
        }
        temp_r0_10 = M2C_FIELD(arg0, u8 *, 0xE6);
        if ((s32) temp_r0_10 >= 0) {
            if ((s32) temp_r0_10 < 4) {
                var_f1 = lbl_8038736C;
                temp_r5_8 = (u8 *)&lbl_802B22D0 + 0x4E0 + (temp_r0_10 * 0x50);
                M2C_FIELD(temp_r5_8, s32 *, 0) = 0;
                temp_f0_5 = var_f1 * -lbl_80385AF8;
                M2C_FIELD(temp_r5_8, s32 *, 4) = 0;
                M2C_FIELD(temp_r5_8, s16 *, 8) = (s16) temp_f0_5;
                M2C_FIELD(temp_r5_8, s16 *, 0xC) = 0;
                M2C_FIELD(temp_r5_8, s16 *, 0xA) = 0;
                M2C_FIELD(temp_r5_8, s8 *, 0x12) = 0xFF;
                M2C_FIELD(temp_r5_8, s8 *, 0x13) = 0;
                M2C_FIELD(temp_r5_8, s32 *, 0x14) = 0;
                M2C_FIELD(temp_r5_8, s32 *, 0x18) = 0;
                M2C_FIELD(temp_r5_8, s16 *, 0x1C) = (s16) temp_f0_5;
                M2C_FIELD(temp_r5_8, s16 *, 0x20) = 0;
                M2C_FIELD(temp_r5_8, s16 *, 0x1E) = 0;
                M2C_FIELD(temp_r5_8, s8 *, 0x26) = 0xFF;
                M2C_FIELD(temp_r5_8, s8 *, 0x27) = 0;
                M2C_FIELD(temp_r5_8, s32 *, 0x28) = 0;
                M2C_FIELD(temp_r5_8, s32 *, 0x2C) = 0;
                M2C_FIELD(temp_r5_8, s16 *, 0x30) = (s16) temp_f0_5;
                M2C_FIELD(temp_r5_8, s16 *, 0x34) = 0;
                M2C_FIELD(temp_r5_8, s16 *, 0x32) = 0;
                M2C_FIELD(temp_r5_8, s8 *, 0x3A) = 0xFF;
                M2C_FIELD(temp_r5_8, s8 *, 0x3B) = 0;
                M2C_FIELD(temp_r5_8, s32 *, 0x3C) = 0;
                M2C_FIELD(temp_r5_8, s32 *, 0x40) = 0;
                M2C_FIELD(temp_r5_8, s16 *, 0x44) = (s16) temp_f0_5;
                M2C_FIELD(temp_r5_8, s16 *, 0x48) = 0;
                M2C_FIELD(temp_r5_8, s16 *, 0x46) = 0;
                M2C_FIELD(temp_r5_8, s8 *, 0x4E) = 0xFF;
                M2C_FIELD(temp_r5_8, s8 *, 0x4F) = 0;
            }
        }
        break;
    default:
        temp_r0_11 = M2C_FIELD(arg0, u8 *, 0xE6);
        if ((s32) temp_r0_11 >= 0) {
            if ((s32) temp_r0_11 < 4) {
                var_f1 = lbl_8038736C;
                temp_r5_9 = (u8 *)&lbl_802B22D0 + 0x4E0 + (temp_r0_11 * 0x50);
                M2C_FIELD(temp_r5_9, s32 *, 0) = 0;
                temp_f0_6 = var_f1 * -lbl_80385AF8;
                M2C_FIELD(temp_r5_9, s32 *, 4) = 0;
                M2C_FIELD(temp_r5_9, s16 *, 8) = (s16) temp_f0_6;
                M2C_FIELD(temp_r5_9, s16 *, 0xC) = 0;
                M2C_FIELD(temp_r5_9, s16 *, 0xA) = 0;
                M2C_FIELD(temp_r5_9, s8 *, 0x12) = 0xFF;
                M2C_FIELD(temp_r5_9, s8 *, 0x13) = 0;
                M2C_FIELD(temp_r5_9, s32 *, 0x14) = 0;
                M2C_FIELD(temp_r5_9, s32 *, 0x18) = 0;
                M2C_FIELD(temp_r5_9, s16 *, 0x1C) = (s16) temp_f0_6;
                M2C_FIELD(temp_r5_9, s16 *, 0x20) = 0;
                M2C_FIELD(temp_r5_9, s16 *, 0x1E) = 0;
                M2C_FIELD(temp_r5_9, s8 *, 0x26) = 0xFF;
                M2C_FIELD(temp_r5_9, s8 *, 0x27) = 0;
                M2C_FIELD(temp_r5_9, s32 *, 0x28) = 0;
                M2C_FIELD(temp_r5_9, s32 *, 0x2C) = 0;
                M2C_FIELD(temp_r5_9, s16 *, 0x30) = (s16) temp_f0_6;
                M2C_FIELD(temp_r5_9, s16 *, 0x34) = 0;
                M2C_FIELD(temp_r5_9, s16 *, 0x32) = 0;
                M2C_FIELD(temp_r5_9, s8 *, 0x3A) = 0xFF;
                M2C_FIELD(temp_r5_9, s8 *, 0x3B) = 0;
                M2C_FIELD(temp_r5_9, s32 *, 0x3C) = 0;
                M2C_FIELD(temp_r5_9, s32 *, 0x40) = 0;
                M2C_FIELD(temp_r5_9, s16 *, 0x44) = (s16) temp_f0_6;
                M2C_FIELD(temp_r5_9, s16 *, 0x48) = 0;
                M2C_FIELD(temp_r5_9, s16 *, 0x46) = 0;
                M2C_FIELD(temp_r5_9, s8 *, 0x4E) = 0xFF;
                M2C_FIELD(temp_r5_9, s8 *, 0x4F) = 0;
            }
        }
        break;
    }
    __m2c_bw16 = (fn_80032E6C(arg0, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    temp_f1_4 = (*( f32 *)(void *)&__m2c_bw16);
    if ((u8) M2C_FIELD(temp_r31_2, u8 *, 0) != 0) {
        fn_80039C1C((u32) M2C_FIELD(arg0, u8 *, 0xE6), arg1, (u32) (s8) M2C_FIELD(arg1, u8 *, 0x22), 1U, ((s32)0), ((s32)0), ((s32)0), temp_f1_4, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
    M2C_FIELD(((u8 *)&lbl_802A2B60 + (M2C_FIELD(arg0, u8 *, 0xE6) * 0x48)), u32 *, 0x28) = var_r30;
    return var_r24;
}
