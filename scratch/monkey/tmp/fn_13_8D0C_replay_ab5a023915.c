#include "types.h"

extern M2C_UNK fn_13_5BA0();                         /* extern */
extern M2C_UNK memset();           /* extern */
extern void fn_13_5258();
extern void fn_13_57FC();
__declspec(section ".data") extern M2C_UNK lbl_13_bss_450;
__declspec(section ".data") extern M2C_UNK lbl_13_bss_460;
__declspec(section ".data") extern u16 lbl_13_bss_46C;
__declspec(section ".data") extern M2C_UNK lbl_13_bss_478;
__declspec(section ".data") extern M2C_UNK lbl_13_data_148;
__declspec(section ".data") extern s16 lbl_13_data_150;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_3D0;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_4F8;
__declspec(section ".data") extern f32 lbl_13_rodata_6A0;
__declspec(section ".data") extern f32 lbl_13_rodata_6A4;
__declspec(section ".data") extern f32 lbl_13_rodata_6A8;
__declspec(section ".data") extern f32 lbl_13_rodata_6AC;
__declspec(section ".data") extern f32 lbl_13_rodata_6B0;
__declspec(section ".data") extern f32 lbl_13_rodata_6BC;
__declspec(section ".data") extern f32 lbl_13_rodata_6C4;
__declspec(section ".data") extern f32 lbl_13_rodata_6D0;
__declspec(section ".data") extern f32 lbl_13_rodata_6E4;
__declspec(section ".data") extern f32 lbl_13_rodata_708;
__declspec(section ".data") extern f32 lbl_13_rodata_728;
__declspec(section ".data") extern f32 lbl_13_rodata_73C;
__declspec(section ".data") extern f32 lbl_13_rodata_748;
__declspec(section ".data") extern f32 lbl_13_rodata_74C;
__declspec(section ".data") extern f32 lbl_13_rodata_750;
__declspec(section ".data") extern f32 lbl_13_rodata_754;
__declspec(section ".data") extern f32 lbl_13_rodata_758;
extern M2C_UNK lbl_80230734;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802A2D20;
extern M2C_UNK lbl_802A3050;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B08;
extern M2C_UNK lbl_80386170;

void fn_13_8D0C(u8 *arg0) {
    u8 sp_frame[352] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(M2C_UNK *)(sp_frame + 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))
#define arg_sp4C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(u32* *)(sp_frame + 0x30))
#define arg_sp54 (*(s32 *)(sp_frame + 0x34))
#define arg_sp58 (*(u32* *)(sp_frame + 0x38))
#define arg_sp5C (*(s32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(s32 *)(sp_frame + 0x40))
#define arg_sp64 (*(s32 *)(sp_frame + 0x44))
#define arg_sp68 (*(s32 *)(sp_frame + 0x48))
#define arg_sp6C (*(s32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(s32 *)(sp_frame + 0x50))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp78 (*(M2C_UNK *)(sp_frame + 0x58))
#define arg_sp80 (*(u32* *)(sp_frame + 0x60))
#define arg_sp84 (*(s32 *)(sp_frame + 0x64))
#define arg_sp88 (*(u32* *)(sp_frame + 0x68))
#define arg_sp8C (*(s32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(u32* *)(sp_frame + 0x70))
#define arg_sp94 (*(s32 *)(sp_frame + 0x74))
#define arg_sp98 (*(M2C_UNK *)(sp_frame + 0x78))
#define arg_spA0 (*(s32 *)(sp_frame + 0x80))
#define arg_spA4 (*(s32 *)(sp_frame + 0x84))
#define arg_spA8 (*(M2C_UNK *)(sp_frame + 0x88))
#define arg_spB0 (*(s32 *)(sp_frame + 0x90))
#define arg_spB4 (*(s32 *)(sp_frame + 0x94))
#define arg_spB8 (*(f32 *)(sp_frame + 0x98))
#define arg_spBC (*(f32 *)(sp_frame + 0x9C))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spCC (*(f32 *)(sp_frame + 0xAC))
#define arg_spD0 (*(s32 *)(sp_frame + 0xB0))
#define arg_spD4 (*(s32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(s32 *)(sp_frame + 0xB8))
#define arg_spE0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spE4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spE8 (*(f32 *)(sp_frame + 0xC8))
#define arg_spF0 (*(f32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(f32 *)(sp_frame + 0xD4))
#define arg_spF8 (*(f32 *)(sp_frame + 0xD8))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3;
    f32 temp_f3_2;
    s16 temp_r3_4;
    s16 temp_r3_5;
    s16 temp_r3_6;
    s16 temp_r5_3;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r30;
    s32 var_r4_4;
    s32 var_r7;
    u16 var_r4;
    u16 var_r4_2;
    u32 *temp_r3_7;
    u32 *temp_r3_8;
    u32 *temp_r3_9;
    u32 *temp_r5_4;
    u32 *temp_r6;
    u32 *var_r28;
    u32 *var_r5;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r0_3;
    u8 var_r4_3;
    u8 var_r4_5;
    u8 var_r4_6;
    u8 var_r7_2;
    u8 *temp_r29;
    u8 *temp_r3_3;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    var_r28 = M2C_FIELD(&lbl_13_bss_450, u32 **, 0);
    if (var_r28 != NULL) {
        if ((u32) *var_r28 == (u32) M2C_FIELD(&lbl_13_bss_450, u32 *, 4)) {

        } else {
            goto block_3;
        }
    } else {
block_3:
        var_r28 = NULL;
    }
    if (var_r28 != NULL) {
        fn_8001FDE0(arg0);
        M2C_FIELD(arg0, f32 *, 0x10C) = (f32) (M2C_FIELD(arg0, f32 *, 0x10C) - lbl_80385B08);
        temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
        switch (temp_r0) {                          /* switch 1 */
        case 0:                                     /* switch 1 */
            M2C_FIELD(arg0, s8 *, 0x223) = 0;
            if ((u16) lbl_13_bss_46C > 0x10EAU) {
                if ((u16) lbl_13_bss_46C < 0x1324U) {
                    M2C_FIELD(arg0, u32 *, 0x34) = 6U;
                } else {
                    goto block_10;
                }
            } else {
block_10:
                if ((s16) lbl_13_data_150 >= 0) {
                    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
                        M2C_FIELD(arg0, s16 *, 0x21C) = (s16) lbl_13_data_150;
                        lbl_13_data_150 = -1;
                        M2C_FIELD(arg0, u32 *, 0x34) = 1U;
                    }
                }
                M2C_FIELD(arg0, s16 *, 0x1EE) = 0x7FFF;
                M2C_FIELD(arg0, u16 *, 0xE2) = 0U;
            }
            break;
        case 1:                                     /* switch 1 */
            M2C_FIELD(arg0, s32 *, 0x218) = (s32) *((u8 *)&lbl_13_bss_478 + 0x260 + (M2C_FIELD(arg0, s16 *, 0x21C) * 4));
            M2C_FIELD(arg0, s16 *, 0x220) = (s16) *((u8 *)&lbl_13_bss_478 + 0x2B0 + (M2C_FIELD(arg0, s16 *, 0x21C) * 2));
            M2C_FIELD(arg0, s16 *, 0x21E) = 0;
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
            /* fallthrough */
        case 2:                                     /* switch 1 */
            if ((s16) M2C_FIELD(arg0, s16 *, 0x21E) < (s16) M2C_FIELD(arg0, s16 *, 0x220)) {
                fn_13_5BA0(arg0);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
            case 3:                                 /* switch 1 */
                M2C_FIELD(arg0, f32 *, 0x20C) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) + M2C_FIELD(arg0, f32 *, 0x210));
                if (M2C_FIELD(arg0, f32 *, 0x20C) > lbl_13_rodata_6BC) {
                    M2C_FIELD(arg0, f32 *, 0x20C) = (f32) lbl_13_rodata_6BC;
                }
                var_r0 = M2C_FIELD(arg0, s32 *, 0x1F0);
                temp_r5 = M2C_FIELD(arg0, s32 *, 0x1FC);
                temp_f3 = (lbl_13_rodata_6BC - fn_8015EFD0((s32) (lbl_13_rodata_708 * M2C_FIELD(arg0, f32 *, 0x20C)))) * lbl_13_rodata_6A4;
                ((s32)0);
                if (temp_f3 == lbl_13_rodata_6BC) {

                } else {
                    var_r4 = var_r0 - temp_r5;
                    if ((s32) var_r4 >= 0x8000) {
                        var_r4 += 0xFFFF0000;
                    }
                    var_r0 = (s32) (u16) ((s32) (temp_f3 * (f32) var_r4) + temp_r5);
                }
                M2C_FIELD(arg0, s32 *, 0x160) = var_r0;
                var_r0_2 = M2C_FIELD(arg0, s32 *, 0x1F4);
                temp_r5_2 = M2C_FIELD(arg0, s32 *, 0x200);
                ((s32)0);
                if (temp_f3 == lbl_13_rodata_6BC) {

                } else {
                    var_r4_2 = var_r0_2 - temp_r5_2;
                    if ((s32) var_r4_2 >= 0x8000) {
                        var_r4_2 += 0xFFFF0000;
                    }
                    var_r0_2 = (s32) (u16) ((s32) (temp_f3 * (f32) var_r4_2) + temp_r5_2);
                }
                M2C_FIELD(arg0, s32 *, 0x164) = var_r0_2;
                temp_f1 = M2C_FIELD(arg0, f32 *, 0x204);
                M2C_FIELD(arg0, f32 *, 0x168) = (f32) ((temp_f3 * (M2C_FIELD(arg0, f32 *, 0x1F8) - temp_f1)) + temp_f1);
                if ((s32) M2C_FIELD(arg0, u16 *, 0xE2) <= (s16) M2C_FIELD(arg0, s16 *, 0x1EE)) {
                    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
                        goto block_32;
                    }
                    ((s32)0);
                    if (M2C_FIELD(arg0, f32 *, 0x20C) == lbl_13_rodata_6BC) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 2U;
                    }
                } else {
block_32:
                    M2C_FIELD(arg0, u32 *, 0x34) = 4U;
                }
            } else {
                M2C_FIELD(arg0, u32 *, 0x34) = 0U;
            }
            break;
        case 4:                                     /* switch 1 */
            M2C_FIELD(arg0, u32 *, 0x34) = 4U;
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x168) == lbl_13_rodata_748) {
                M2C_FIELD(arg0, f32 *, 0x168) = (f32) lbl_13_rodata_748;
            }
            arg_sp38 = 0;
            arg_sp3C = -1;
            fn_800D335C((u32) &arg_sp40, (u32) &arg_sp38, (u32) arg0, 0xF1U, (u32) &lbl_802A2B50, 0U, 0U, 1U, lbl_13_rodata_6D0);
            arg_sp48 = arg_sp38;
            arg_sp4C = arg_sp3C;
            fn_800D2EF8(&arg_sp48, (s32) (arg0 + 0x40));
            fn_80094D18((s32) ((u8 *)&lbl_13_bss_478 + 0x192C), 0x1B, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(arg0, f32 *, 0x10C) = (f32) lbl_13_rodata_6BC;
            M2C_FIELD(arg0, u8 *, 0x222) = 1U;
            M2C_FIELD(arg0, s8 *, 0x223) = 1;
            M2C_FIELD(arg0, u8 *, 0x224) = 0U;
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
            /* fallthrough */
        case 5:                                     /* switch 1 */
            M2C_FIELD(arg0, u16 *, 0xE2) = 0U;
            M2C_FIELD(arg0, f32 *, 0x168) = (f32) ((lbl_13_rodata_73C * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x168));
            if (M2C_FIELD(arg0, f32 *, 0x168) > lbl_13_rodata_74C) {
                M2C_FIELD(arg0, f32 *, 0x168) = (f32) lbl_13_rodata_74C;
            }
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x10C) == lbl_13_rodata_6A0) {
                M2C_FIELD(arg0, u32 *, 0x34) = 0U;
                M2C_FIELD(arg0, u8 *, 0x222) = 0U;
            }
            break;
        case 6:                                     /* switch 1 */
            M2C_FIELD(arg0, s8 *, 0x223) = 1;
            M2C_FIELD(arg0, f32 *, 0x184) = (f32) lbl_13_rodata_6E4;
            M2C_FIELD(arg0, s16 *, 0x1EE) = (s16) M2C_FIELD(&lbl_13_data_148, s16 *, 2);
            M2C_FIELD(arg0, f32 *, 0x208) = (f32) lbl_13_rodata_750;
            fn_80094D18((s32) ((u8 *)&lbl_13_bss_478 + 0x192C), 0x18, (s32) &lbl_13_data_148, ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
            /* fallthrough */
        case 7:                                     /* switch 1 */
            M2C_FIELD(arg0, f32 *, 0x208) = (f32) -((lbl_13_rodata_6C4 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x208));
            if (M2C_FIELD(arg0, f32 *, 0x208) < lbl_13_rodata_754) {
                fn_80094D18((s32) ((u8 *)&lbl_13_bss_478 + 0x192C), 0x1A, (s32) &lbl_13_rodata_6C4, ((s32)0), ((s32)0), ((s32)0));
                M2C_FIELD(arg0, f32 *, 0x208) = (f32) lbl_13_rodata_754;
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) lbl_13_rodata_6B0;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                M2C_FIELD(arg0, f32 *, 0x184) = (f32) lbl_13_rodata_6A4;
            }
            break;
        case 8:                                     /* switch 1 */
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x10C) == lbl_13_rodata_6A0) {
                fn_80094D18((s32) ((u8 *)&lbl_13_bss_478 + 0x192C), 0x15, (s32) &lbl_80385B08, ((s32)0), ((s32)0), ((s32)0));
                temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
                if (temp_r3 != 0) {
                    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_13_57FC);
                    M2C_FIELD(temp_r3, void **, 0x38) = arg0;
                    if (arg0 != NULL) {
                        M2C_FIELD(temp_r3, s32 *, 0x3C) = (s32) M2C_FIELD(arg0, s32 *, 0);
                    }
                    M2C_FIELD(temp_r3, M2C_UNK **, 0x4C) = &lbl_13_rodata_4F8;
                    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(arg0, s32 *, 0x250), -1, 0x400);
                    temp_r3_2 = temp_ret;
                    if (temp_r3_2 != 0) {
                        fn_8002010C(temp_r3_2, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
                        M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_13_5258);
                        M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) & 0xFFFE);
                        M2C_FIELD(temp_r3_2, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB0) | 0x80);
                        M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) lbl_13_rodata_6A8;
                        M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) lbl_13_rodata_6AC;
                        M2C_FIELD(temp_r3_2, void **, 0xC8) = arg0;
                        if (arg0 != NULL) {
                            M2C_FIELD(temp_r3_2, s32 *, 0xCC) = (s32) M2C_FIELD(arg0, s32 *, 0);
                        }
                        M2C_FIELD(temp_r3_2, f32 *, 0xD0) = (f32) lbl_13_rodata_6B0;
                    }
                }
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) lbl_13_rodata_6B0;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
            }
            break;
        case 9:                                     /* switch 1 */
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x10C) == lbl_13_rodata_6A0) {
                M2C_FIELD(arg0, u32 *, 0x34) = 0xCU;
            }
            break;
        case 12:                                    /* switch 1 */
            fn_80094D18((s32) ((u8 *)&lbl_13_bss_478 + 0x192C), 0xB, (s32) &lbl_80385B08, ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
            break;
        case 13:                                    /* switch 1 */
            M2C_FIELD(arg0, f32 *, 0x208) = (f32) ((lbl_13_rodata_6A4 * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x208));
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x208) == lbl_13_rodata_750) {
                M2C_FIELD(arg0, f32 *, 0x208) = (f32) lbl_13_rodata_750;
                fn_80094D18((s32) ((u8 *)&lbl_13_bss_478 + 0x192C), 0xD, (s32) &lbl_80385B08, ((s32)0), ((s32)0), ((s32)0));
                if ((u16) lbl_13_bss_46C > 0x1518U) {
                    M2C_FIELD(arg0, u32 *, 0x34) = 0U;
                } else {
                    M2C_FIELD(arg0, u32 *, 0x34) = 6U;
                }
            }
            break;
        case 14:                                    /* switch 1 */
            M2C_FIELD(arg0, u16 *, 0xE2) = 0U;
            M2C_FIELD(arg0, f32 *, 0x10C) = (f32) lbl_13_rodata_6B0;
            M2C_FIELD(arg0, u8 *, 0x222) = 1U;
            M2C_FIELD(arg0, u8 *, 0x224) = 0U;
            arg_sp20 = 0;
            arg_sp24 = -1;
            fn_800D335C((u32) &arg_sp28, (u32) &arg_sp20, (u32) arg0, 0xF1U, (u32) &lbl_802A2B50, 0U, 0U, 1U, lbl_13_rodata_6D0);
            arg_sp30 = arg_sp20;
            arg_sp34 = arg_sp24;
            fn_800D2EF8(&arg_sp30, (s32) (arg0 + 0x40));
            fn_80094D18((s32) ((u8 *)&lbl_13_bss_478 + 0x192C), 0x1B, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
            break;
        case 15:                                    /* switch 1 */
            M2C_FIELD(arg0, f32 *, 0x208) = (f32) ((lbl_13_rodata_6A4 * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x208));
            if (M2C_FIELD(arg0, f32 *, 0x208) > lbl_13_rodata_750) {
                M2C_FIELD(arg0, f32 *, 0x208) = (f32) lbl_13_rodata_750;
                M2C_FIELD(arg0, u8 *, 0x222) = 0U;
                if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
                    if ((u16) lbl_13_bss_46C > 0x1518U) {
                        M2C_FIELD(arg0, u32 *, 0x34) = 0U;
                    } else {
                        M2C_FIELD(arg0, u32 *, 0x34) = 6U;
                    }
                }
            }
            break;
        }
        temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x34);
        if ((s32) temp_r0_2 >= 6) {
            if ((s32) temp_r0_2 <= 0xF) {
                fn_80106DBC(&arg_sp1C, &arg_sp18);
                temp_f1_2 = arg_sp18 + (f32) arg_sp1C;
                arg_sp18 = temp_f1_2;
                temp_f1_3 = temp_f1_2 - M2C_FIELD(arg0, f32 *, 0x208);
                arg_sp18 = temp_f1_3;
                temp_r4 = (s32) temp_f1_3;
                arg_sp1C = temp_r4;
                arg_sp18 = temp_f1_3 - (f32) temp_r4;
                fn_80106DE0((s32) &arg_spF0, temp_r4, ((s32)0));
                M2C_FIELD(arg0, f32 *, 0x120) = arg_spF0;
                M2C_FIELD(arg0, f32 *, 0x124) = arg_spF4;
                M2C_FIELD(arg0, f32 *, 0x128) = arg_spF8;
                if ((s32) M2C_FIELD(arg0, u32 *, 0x34) <= 0xD) {
                    if ((s32) M2C_FIELD(arg0, u16 *, 0xE2) <= (s16) M2C_FIELD(arg0, s16 *, 0x1EE)) {
                        if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
                            goto block_78;
                        }
                    } else {
block_78:
                        M2C_FIELD(arg0, u32 *, 0x34) = 0xEU;
                        M2C_FIELD(arg0, u16 *, 0xE2) = 0U;
                    }
                }
                fn_80030C70(arg0 + 0x120, (s32) (var_r28 + 0x40), &arg_sp10, &arg_sp10, &arg_sp14);
                M2C_FIELD(arg0, s32 *, 0x160) = (s32) arg_sp10;
                M2C_FIELD(arg0, s32 *, 0x164) = (s32) arg_sp10;
                M2C_FIELD(arg0, f32 *, 0x168) = arg_sp14;
            } else {
                goto block_80;
            }
        } else {
block_80:
            fn_8015D214((s32) (var_r28 + 0x40));
            fn_80030D10(arg0 + 0x100, (s32) (s16) M2C_FIELD(arg0, s32 *, 0x160), (s32) (s16) M2C_FIELD(arg0, s32 *, 0x164), ((s32)0));
            fn_8015EA1C(arg0 + 0x120, arg0 + 0x100, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(arg0, f32 *, 0x184) = (f32) lbl_13_rodata_6E4;
        }
        temp_r3_3 = (u8 *)&lbl_13_bss_478 + 0x192C;
        if ((s8) M2C_FIELD(temp_r3_3, u8 *, 0x21) != 0) {
            temp_r3_4 = M2C_FIELD(temp_r3_3, s16 *, 6);
            var_r30 = -1;
            switch (temp_r3_4) {                    /* switch 2 */
            case 23:                                /* switch 2 */
                var_r30 = 0x66;
                break;
            case 22:                                /* switch 2 */
                var_r30 = 0x69;
                break;
            case 21:                                /* switch 2 */
                var_r30 = 0x67;
                break;
            case 14:                                /* switch 2 */
                var_r30 = 0x68;
                break;
            case 24:                                /* switch 2 */
                var_r30 = 0x6B;
                break;
            case 28:                                /* switch 2 */
                var_r30 = 0x6C;
                break;
            case 31:                                /* switch 2 */
                var_r30 = 0x6C;
                break;
            case 27:                                /* switch 2 */
                var_r30 = 0x6D;
                break;
            }
            if (var_r30 >= 0) {
                fn_80091020((u32) M2C_FIELD(arg0, s16 *, 0x234), lbl_13_rodata_6A0);
                M2C_FIELD(arg0, s16 *, 0x234) = fn_800911D4((u32) var_r30, (u32) (arg0 + 0x80), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_13_rodata_6BC, lbl_13_rodata_6A0);
            }
        }
        __m2c_bw1 = (fn_80094654(lbl_13_rodata_6BC, ((s32)0), ((s32)0)));
        fn_800940CC((u32) ((u8 *)&lbl_13_bss_478 + 0x10EC), (u32) ((u8 *)&lbl_13_bss_478 + 0x192C), (u32) (&lbl_80230734 + 0x148), (*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 8);
        M2C_FIELD(arg0, f32 *, 0x14C) = fn_800317AC(0x1AE, (s32) &lbl_13_rodata_6A0, (s32) &lbl_13_bss_460, ((s32)0));
        M2C_FIELD(arg0, f32 *, 0x154) = fn_800317AC(0x1AE, (s32) &lbl_13_rodata_6A0, ((s32)0), ((s32)0));
        fn_8015E8A8(&arg_spB8, arg0 + 0x120, arg0 + 0x110);
        temp_r29 = arg0 + 0x130;
        temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x14C) * lbl_80385B08;
        arg_spB8 *= temp_f3_2;
        arg_spBC *= temp_f3_2;
        arg_spC0 *= temp_f3_2;
        fn_8015E8A8(&arg_spC4, arg0 + 0x140, temp_r29);
        fn_8015E874(&arg_spC4, &arg_spC4, &arg_spB8);
        __m2c_bw2 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        if ((*( f32 *)(void *)&__m2c_bw2) > M2C_FIELD(arg0, f32 *, 0x154)) {
            fn_8015E8DC(&arg_spC4, &arg_spC4, ((s32)0));
        }
        M2C_FIELD(arg0, f32 *, 0x130) = (f32) (M2C_FIELD(arg0, f32 *, 0x130) + arg_spC4);
        M2C_FIELD(arg0, f32 *, 0x134) = (f32) (M2C_FIELD(arg0, f32 *, 0x134) + arg_spC8);
        M2C_FIELD(arg0, f32 *, 0x138) = (f32) (M2C_FIELD(arg0, f32 *, 0x138) + arg_spCC);
        fn_8015E8DC(&arg_spC4, temp_r29, (s32) &lbl_80385B08);
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) + arg_spC4);
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) + arg_spC8);
        M2C_FIELD(arg0, f32 *, 0x118) = (f32) (M2C_FIELD(arg0, f32 *, 0x118) + arg_spCC);
        fn_8015E8A8(&arg_spE0, var_r28 + 0x80, arg0 + 0x110);
        __m2c_bw3 = (fn_8015E904(&arg_spE0, &arg_spE0));
        M2C_FIELD(arg0, f32 *, 0x180) = fn_800317AC(0x1AE, (s32) (u32) (u64) fn_800319F0((u32) (arg0 + 0x90), (u32) (arg0 + 0x94), (u32) &arg_spE0, (*( f32 *)(void *)&__m2c_bw3), ((s32)0), ((s32)0), ((s32)0)), ((s32)0), ((s32)0));
        M2C_FIELD(arg0, f32 *, 0x178) = (f32) (M2C_FIELD(arg0, f32 *, 0x178) - lbl_80385B08);
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x178) == lbl_13_rodata_6A0) {
            M2C_FIELD(arg0, f32 *, 0x178) = (f32) ((lbl_13_rodata_758 * (f32) fn_800203E4(0x7D0)) + lbl_13_rodata_6A4);
            M2C_FIELD(arg0, s16 *, 0x174) = (s16) (fn_800203E4(0x1FFF) + 0x2000);
            temp_r3_5 = M2C_FIELD(arg0, s16 *, 0x174);
            if (temp_r3_5 & 1) {
                M2C_FIELD(arg0, s16 *, 0x174) = (s16) -temp_r3_5;
            }
        }
        M2C_FIELD(arg0, f32 *, 0x17C) = (f32) (M2C_FIELD(arg0, f32 *, 0x17C) - lbl_80385B08);
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x17C) == lbl_13_rodata_6A0) {
            M2C_FIELD(arg0, f32 *, 0x17C) = (f32) ((lbl_13_rodata_758 * (f32) fn_800203E4(0x7D0)) + lbl_13_rodata_6A4);
            M2C_FIELD(arg0, s16 *, 0x176) = (s16) (fn_800203E4(0x1FFF) + 0x800);
            temp_r3_6 = M2C_FIELD(arg0, s16 *, 0x176);
            if (temp_r3_6 & 1) {
                M2C_FIELD(arg0, s16 *, 0x176) = (s16) -temp_r3_6;
            }
        }
        M2C_FIELD(arg0, s16 *, 0x170) = fn_80031848((s32) M2C_FIELD(arg0, s16 *, 0x170), (s32) M2C_FIELD(arg0, s16 *, 0x174), 0x25, 0);
        M2C_FIELD(arg0, s16 *, 0x172) = fn_80031848((s32) M2C_FIELD(arg0, s16 *, 0x172), (s32) M2C_FIELD(arg0, s16 *, 0x176), 0x25, 0);
        M2C_FIELD(arg0, s16 *, 0x16C) = (s16) (M2C_FIELD(arg0, s16 *, 0x16C) + ((s16) M2C_FIELD(arg0, s16 *, 0x170) / (s32) lbl_80385AF4));
        M2C_FIELD(arg0, s16 *, 0x16E) = (s16) (M2C_FIELD(arg0, s16 *, 0x16E) + ((s16) M2C_FIELD(arg0, s16 *, 0x172) / (s32) lbl_80385AF4));
        temp_f30 = M2C_FIELD(arg0, f32 *, 0x180);
        temp_f31 = fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x16C));
        arg_spE0 = temp_f30 * fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x16E)) * temp_f31;
        temp_f31_2 = fn_8015EFD0((s32) M2C_FIELD(arg0, s16 *, 0x16C));
        arg_spE8 = temp_f30 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x16E)) * temp_f31_2;
        arg_spE4 = temp_f30 * fn_8015F068((s32) M2C_FIELD(arg0, s16 *, 0x16C));
        fn_8015E874(arg0 + 0x80, arg0 + 0x110, &arg_spE0);
        if ((s16) M2C_FIELD(arg0, s16 *, 0x188) != 0) {
            if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
                M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_13_rodata_6BC;
                M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) - ((M2C_FIELD(arg0, s16 *, 0x188) + 9) / 10));
                M2C_FIELD(arg0, u16 *, 0xE2) = (u16) (M2C_FIELD(arg0, u16 *, 0xE2) + ((M2C_FIELD(arg0, s16 *, 0x188) + 9) / 10));
                if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
                    if (fn_8001D1FC() == -1) {
                        M2C_FIELD(arg0, s16 *, 0xDE) = 1;
                    } else {
                        M2C_FIELD(arg0, s16 *, 0xDE) = 0;
                        fn_80020FD4((u32) arg0);
                        M2C_FIELD(arg0, f32 *, 0x238) = (f32) lbl_13_rodata_6A0;
                    }
                }
                memset(arg0 + 0x18C, 0, 0x2C);
                memset(arg0 + 0x1B8, 0, 0x24);
                M2C_FIELD(arg0, s16 *, 0x188) = 0;
            }
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
            M2C_FIELD(arg0, f32 *, 0x238) = (f32) (M2C_FIELD(arg0, f32 *, 0x238) - lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x238) == lbl_13_rodata_6A0) {
                arg_spB0 = 0;
                arg_spB4 = -1;
                fn_800203E4(0x64);
                fn_800203E4(0x64);
                fn_800203E4(0x64);
                M2C_FIELD(arg0, f32 *, 0x238) = (f32) (lbl_13_rodata_6A4 + ((f32) fn_800203E4(0x32) / lbl_13_rodata_73C));
                fn_800D335C((u32) &arg_spA8, (u32) &arg_spB0, (u32) arg0, 0x265U, (u32) &lbl_802A2B50, 0U, 0U, 1U, lbl_13_rodata_6D0);
                arg_spA0 = arg_spB0;
                arg_spA4 = arg_spB4;
                fn_800D2EF8(&arg_spA0, (s32) (arg0 + 0x40));
            }
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 0xE0) > 0) {
            fn_800FCC9C(0x43300000);
        }
        M2C_FIELD(&lbl_802A2D20, s16 *, 0xCC) = (s16) M2C_FIELD(arg0, s16 *, 0xDE);
        M2C_FIELD(&lbl_802A2D20, s16 *, 0xD0) = (s16) (s8) M2C_FIELD(arg0, u8 *, 0x222);
        if ((s8) M2C_FIELD(arg0, u8 *, 0x224) != 0) {
            temp_r3_7 = M2C_FIELD(arg0, u32 **, 0x228);
            var_r4_3 = 0;
            if (temp_r3_7 != NULL) {
                if ((u32) *temp_r3_7 == (u32) M2C_FIELD(arg0, u32 *, 0x22C)) {
                    var_r4_3 = 1;
                }
            }
            if (var_r4_3 == 0) {
                temp_r5_3 = M2C_FIELD(arg0, s16 *, 0x220);
                var_r7 = 0;
                var_r4_4 = 0;
loop_124:
                if (var_r7 < temp_r5_3) {
                    if ((s16) *(M2C_FIELD(arg0, u8 ***, 0x218) + (var_r4_4 + 0x12)) != 0xA) {
                        var_r4_4 += 0x18;
                        var_r7 += 1;
                        goto loop_124;
                    }
                }
                if (var_r7 < temp_r5_3) {
                    temp_f30_2 = M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x218) + (var_r7 * 0x18)), f32 *, 0xC);
                    temp_f31_3 = (f32) M2C_FIELD((&lbl_802A3050 + (M2C_FIELD(arg0, s16 *, 0xF6) * 0x28)), s16 *, 0x24) / lbl_13_rodata_73C;
                    arg_spD0 = M2C_FIELD(&lbl_13_rodata_3D0, s32 *, 0);
                    arg_spD4 = M2C_FIELD(&lbl_13_rodata_3D0, s32 *, 4);
                    arg_spD8 = M2C_FIELD(&lbl_13_rodata_3D0, s32 *, 8);
                    fn_800D335C((u32) &arg_sp98, (u32) (arg0 + 0x228), (u32) arg0, 0x263U, (u32) &arg_spD0, 0U, 0U, 1U, lbl_13_rodata_6A0);
                    arg_sp90 = M2C_FIELD(arg0, u32 **, 0x228);
                    arg_sp94 = M2C_FIELD(arg0, u32 *, 0x22C);
                    fn_800D2EF8(&arg_sp90, (s32) (arg0 + 0x40));
                    arg_sp88 = M2C_FIELD(arg0, u32 **, 0x228);
                    arg_sp8C = M2C_FIELD(arg0, u32 *, 0x22C);
                    fn_800D24DC(&arg_sp88);
                    temp_r5_4 = M2C_FIELD(arg0, u32 **, 0x228);
                    arg_sp80 = temp_r5_4;
                    arg_sp84 = M2C_FIELD(arg0, u32 *, 0x22C);
                    fn_800D22B4(&arg_sp80, (s32) &lbl_13_rodata_6A0, (s32) temp_r5_4);
                    var_r5 = M2C_FIELD(arg0, u32 **, 0x228);
                    var_r4_5 = 0;
                    if (var_r5 != NULL) {
                        if ((u32) *var_r5 == (u32) M2C_FIELD(arg0, u32 *, 0x22C)) {
                            var_r4_5 = 1;
                        }
                    }
                    if (var_r4_5 != 0) {
                        var_r7_2 = 0;
                        if (var_r5 != NULL) {
                            if ((u32) *var_r5 == (u32) M2C_FIELD(arg0, u32 *, 0x22C)) {
                                var_r7_2 = 1;
                            }
                        }
                        if (var_r7_2 != 0) {

                        } else {
                            var_r5 = NULL;
                        }
                        fn_800D335C((u32) &arg_sp78, (u32) &lbl_80386170, (u32) var_r5, 0x266U, (u32) &arg_spD0, 0U, 0U, 1U, lbl_13_rodata_6B0);
                        arg_sp70 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                        arg_sp74 = M2C_FIELD(&lbl_80386170, s32 *, 4);
                        fn_800D2EF8(&arg_sp70, (s32) (arg0 + 0x40));
                        arg_sp68 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                        arg_sp6C = M2C_FIELD(&lbl_80386170, s32 *, 4);
                        fn_800D32DC(&arg_sp68, 1, (s32) &lbl_13_rodata_728, M2C_FIELD(&lbl_80386170, s32 *, 0));
                        arg_sp60 = M2C_FIELD(&lbl_80386170, s32 *, 0);
                        arg_sp64 = M2C_FIELD(&lbl_80386170, s32 *, 4);
                        fn_800D1EF8(&arg_sp60, 5);
                    }
                }
            }
        } else {
            temp_r3_8 = M2C_FIELD(arg0, u32 **, 0x228);
            var_r4_6 = 0;
            if (temp_r3_8 != NULL) {
                if ((u32) *temp_r3_8 == (u32) M2C_FIELD(arg0, u32 *, 0x22C)) {
                    var_r4_6 = 1;
                }
            }
            if (var_r4_6 != 0) {
                arg_sp58 = M2C_FIELD(arg0, u32 **, 0x228);
                arg_sp5C = M2C_FIELD(arg0, u32 *, 0x22C);
                fn_800D23DC(&arg_sp58);
                temp_r6 = M2C_FIELD(arg0, u32 **, 0x228);
                arg_sp50 = temp_r6;
                arg_sp54 = M2C_FIELD(arg0, u32 *, 0x22C);
                fn_800D32DC(&arg_sp50, 0, (s32) &lbl_13_rodata_73C, (s32) temp_r6);
                M2C_FIELD(arg0, u32 **, 0x228) = NULL;
                temp_r3_9 = M2C_FIELD(arg0, u32 **, 0x228);
                if (temp_r3_9 != NULL) {
                    var_r0_3 = *temp_r3_9;
                } else {
                    var_r0_3 = -1U;
                }
                M2C_FIELD(arg0, u32 *, 0x22C) = var_r0_3;
            }
        }
        fn_800FE83C(M2C_FIELD(arg0, s32 *, 0x94), 0x17, ((s32)0), ((s32)0), ((s32)0));
    }
}
