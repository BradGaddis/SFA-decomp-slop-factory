#include "types.h"

extern M2C_UNK fn_11_3607C();  /* extern */
extern f32 fn_11_38D38();                      /* extern */
extern M2C_UNK fn_11_3B74C();                   /* extern */
extern s32 fn_11_3BD3C();                       /* extern */
extern M2C_UNK fn_11_3C3DC();                /* extern */
extern M2C_UNK fn_11_3D478();   /* extern */
extern s32 fn_11_3D610();                               /* extern */
extern M2C_UNK fn_11_415E8();      /* extern */
extern s32 fn_11_416B8();                     /* extern */
extern f32 fn_11_418AC();          /* extern */
extern u8 fn_11_41D64(); /* extern */
extern M2C_UNK fn_11_41E04();        /* extern */
extern M2C_UNK fn_11_420F8();             /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_C28;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_C34;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_C40;
__declspec(section ".data") extern f32 lbl_11_rodata_CB8;
__declspec(section ".data") extern f32 lbl_11_rodata_CBC;
__declspec(section ".data") extern f32 lbl_11_rodata_CC0;
__declspec(section ".data") extern f32 lbl_11_rodata_CC8;
__declspec(section ".data") extern f32 lbl_11_rodata_CCC;
__declspec(section ".data") extern f32 lbl_11_rodata_CD0;
__declspec(section ".data") extern f32 lbl_11_rodata_CD4;
__declspec(section ".data") extern f32 lbl_11_rodata_CF4;
__declspec(section ".data") extern f32 lbl_11_rodata_D04;
__declspec(section ".data") extern f32 lbl_11_rodata_D30;
__declspec(section ".data") extern f32 lbl_11_rodata_D48;
__declspec(section ".data") extern f32 lbl_11_rodata_D4C;
__declspec(section ".data") extern f32 lbl_11_rodata_D50;
__declspec(section ".data") extern f32 lbl_11_rodata_D54;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AF8;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;

void fn_11_168E8(u8 *arg0) {
    u8 sp_frame[240] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(s16 *)(sp_frame - 0x8))
#define arg_sp1C (*(u16 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp44 (*(s32 *)(sp_frame + 0x24))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))
#define arg_sp50 (*(s32 *)(sp_frame + 0x30))
#define arg_sp58 (*(s32 *)(sp_frame + 0x38))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x80))
#define arg_spB0 (*(M2C_UNK *)(sp_frame + 0x90))
#define arg_spB4 (*(s16 *)(sp_frame + 0x94))
#define arg_spB8 (*(M2C_UNK *)(sp_frame + 0x98))
#define arg_spC4 (*(M2C_UNK *)(sp_frame + 0xA4))
#define arg_spE4 (*(M2C_UNK *)(sp_frame + 0xC4))
#define arg_spEC (*(M2C_UNK *)(sp_frame + 0xCC))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f5;
    f32 var_f31;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r4;
    s32 temp_cr0_eq;
    s32 temp_r28;
    s32 temp_r29;
    s32 var_r30;
    u16 temp_r3_2;
    u32 temp_r3;
    u32 temp_r5;
    u32 temp_ret_2;
    u8 temp_ret;
    u8 *temp_r29_2;

    temp_r29 = fn_11_3D610(M2C_FIELD(arg0, s32 *, 0x128));
    f32 __m2c_bw1;
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        fn_800FE83C(0, temp_r29, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    }
    if (temp_r29 != 1) {
        if (temp_r29 == 3) {
            goto block_4;
        }
    } else {
block_4:
        fn_11_41E04(&arg_spA0, M2C_FIELD(arg0, s32 *, 0xC0), arg0 + 0x40);
        fn_8010A61C((s32) &arg_spA0, (s32) arg0, M2C_ERROR(/* Read from unset register $r5 */));
    }
    fn_8001FDE0(arg0);
    var_f31 = lbl_11_rodata_CBC;
    var_r30 = 0;
    if ((u32) M2C_FIELD(arg0, u32 *, 0x210) != 0U) {
        if ((u32) M2C_FIELD(arg0, u32 *, 0x104) == 0xEU) {
            if ((s32) M2C_FIELD(arg0, s32 *, 0x94) != (s32) M2C_FIELD(arg0, s32 *, 0x124)) {
                if (M2C_FIELD(arg0, u16 *, 0x12E) & 2) {
                    if (lbl_11_rodata_CF4 == M2C_FIELD(arg0, f32 *, 0x120)) {
                        var_r30 = (s32) (((lbl_11_rodata_CD0 * fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x128), 9)) / lbl_11_rodata_CD4) / lbl_80385AF8);
                    } else {
                        var_r30 = (s32) ((((lbl_11_rodata_CD0 * fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x128), 9)) / lbl_11_rodata_CD4) * lbl_11_rodata_D48) / lbl_80385AF8);
                    }
                }
            }
        } else {
            if ((s32) M2C_FIELD(arg0, s32 *, 0x94) != (s32) M2C_FIELD(arg0, s32 *, 0x124)) {
                var_r30 = (s32) (((lbl_11_rodata_CD0 * fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x128), 9)) / lbl_11_rodata_CD4) / lbl_80385AF8);
            }
            if (lbl_11_rodata_CBC == M2C_FIELD(arg0, f32 *, 0x1A0)) {
                if (lbl_11_rodata_CBC != M2C_FIELD(arg0, f32 *, 0x1A8)) {
                    goto block_16;
                }
            } else {
block_16:
                if (!(M2C_FIELD(arg0, u16 *, 0x12E) & 8)) {
                    var_f31 = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x128), 5);
                }
            }
        }
        fn_11_3D478(M2C_FIELD(arg0, s16 *, 0xF4), M2C_FIELD(arg0, u32 *, 0x210), var_r30, 0, var_f31);
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 0x158) != 0) {
        if ((u32) M2C_FIELD(arg0, u32 *, 0x104) != 0x10U) {
            M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
            M2C_FIELD(arg0, f32 *, 0x138) = (f32) (lbl_11_rodata_D04 + M2C_FIELD(arg0, f32 *, 0x84));
            M2C_FIELD(arg0, f32 *, 0x13C) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
        } else {
            arg_sp90 = fn_8015F068(M2C_FIELD(arg0, s32 *, 0x94));
            arg_sp98 = fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x94));
            fn_8015E8DC(&arg_sp90, &arg_sp90, M2C_ERROR(/* Read from unset register $r5 */));
            arg_sp94 = lbl_11_rodata_CC0;
            fn_8015E874(arg0 + 0x134, arg0 + 0x80, &arg_sp90);
        }
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x1DC);
        if (temp_f2 > lbl_11_rodata_CBC) {
            M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) (temp_f2 - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x1DC) < lbl_11_rodata_CBC) {
                M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) lbl_11_rodata_CBC;
            }
        } else if (fn_80025494((u32) (arg0 + 0x130), lbl_11_rodata_CBC) > 0) {
            M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) lbl_11_rodata_CC0;
        }
    }
    fn_11_3C3DC(arg0, arg0 + 0x160);
    if (M2C_FIELD(arg0, u16 *, 0x12E) & 0x40) {
        temp_r0 = M2C_FIELD(arg0, s16 *, 0xF4);
        if (temp_r0 != 0x2A) {
            if (temp_r0 == 0x2B) {
                goto block_31;
            }
        } else {
block_31:
            fn_800D3124(arg0 + 0x394);
        }
        if (M2C_FIELD(arg0, u16 *, 0x12E) & 0x1000) {
            fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x33U, (u32) (arg0 + 0x1CC), 0U, 0U, 1U, lbl_11_rodata_D30);
            M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFEFFF);
            fn_8009145C(0x37U, (u32) (arg0 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_CC0, lbl_11_rodata_CBC);
        }
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x12E) & 4)) {
        M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) (M2C_FIELD(arg0, f32 *, 0x1A4) - (lbl_11_rodata_D4C * lbl_80385B08 * lbl_80385B08));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x1A4));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0x1A0));
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + M2C_FIELD(arg0, f32 *, 0x1A8));
    }
    fn_11_420F8(arg0 + 0xD0, &lbl_11_rodata_CB8, lbl_11_rodata_CB8);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0xD4));
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x88);
    temp_f1 = temp_f2_2 + M2C_FIELD(arg0, f32 *, 0xD8);
    M2C_FIELD(arg0, f32 *, 0x88) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) lbl_11_rodata_CBC;
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) lbl_11_rodata_CBC;
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) lbl_11_rodata_CBC;
    fn_80024194((u32) arg0, (u32) &arg_sp80, temp_f1, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */));
    fn_11_420F8(&arg_sp80, &lbl_11_rodata_CB8, lbl_11_rodata_CB8);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp80);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp84);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp88);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp70 = temp_f1_2;
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp74 = temp_f5;
    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp78 = temp_f2_3;
    arg_sp74 = temp_f5 + (lbl_11_rodata_CB8 + M2C_FIELD(arg0, f32 *, 0x1D8));
    fn_80067828(temp_f1_2, temp_f2_3, lbl_11_rodata_CC8);
    __m2c_bw1 = (fn_80065284((u32) &arg_sp70, (u32) &arg_spE4, 0U, 0x20U, M2C_FIELD(arg0, f32 *, 0x1D8)));
    temp_f1_3 = (*( f32 *)(void *)&__m2c_bw1);
    temp_cr0_eq = temp_f1_3 == lbl_11_rodata_CBC;
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFFF7F);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_cr0_eq != 0) {
        fn_8015E8DC(&arg_sp70, &arg_spEC, (s32) &lbl_11_rodata_CCC);
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp70);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp74);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp78);
        M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) | 0x80);
    }
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFFBFF);
    arg_sp20 = M2C_FIELD(&lbl_11_rodata_C28, s32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_11_rodata_C28, s32 *, 4);
    arg_sp28 = M2C_FIELD(&lbl_11_rodata_C28, s32 *, 8);
    temp_ret = fn_11_41D64(arg0 + 0x80, &arg_sp20, arg0 + 0x40, M2C_FIELD(&lbl_11_rodata_C28, s32 *, 4), M2C_FIELD(&lbl_11_rodata_C28, s32 *, 0), &lbl_11_rodata_C28);
    temp_f1_4 = (*( f32 *)(void *)&(temp_ret));
    if (temp_ret == 0) {
        M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) | 0x400);
    }
    temp_r5 = M2C_FIELD(arg0, u32 *, 0x1E0);
    if (temp_r5 != 0) {
        temp_r3 = M2C_FIELD(arg0, u32 *, 0x20C);
        if (temp_r3 != 0U) {
            fn_800940CC(temp_r3 + 0x38, (u32) (arg0 + 0x1E4), temp_r5, temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
        } else {
            fn_800940CC((u32) (arg0 + 0x214), (u32) (arg0 + 0x1E4), temp_r5, temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
        }
        fn_80094654(lbl_11_rodata_CC0, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    }
    arg_sp60 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp64 = temp_f1_5;
    temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp68 = temp_f1_6;
    arg_sp64 = temp_f1_5 + lbl_11_rodata_CC0;
    temp_ret_2 = fn_80066520((u32) &arg_sp60, (u32) &arg_spB0, 0U, 0x20U, temp_f1_6);
    fn_80067728(temp_ret_2, (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    fn_11_415E8(&arg_sp50, arg0 + 0x90, &arg_spB8);
    M2C_FIELD(arg0, s32 *, 0x98) = fn_11_416B8(M2C_FIELD(arg0, s32 *, 0x98), arg_sp58, (s32) (lbl_80385AFC << 8) / 256);
    M2C_FIELD(arg0, s32 *, 0x90) = fn_11_416B8(M2C_FIELD(arg0, s32 *, 0x90), arg_sp50, (s32) (lbl_80385AFC << 8) / 256);
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp1C = (s16) M2C_FIELD(arg0, s32 *, 0x98);
    fn_8008DFAC((s32) M2C_FIELD(arg0, s16 *, 0x12C), (s32) &arg_spC4, (s32) &arg_spB8, (s32) &arg_sp18, 0);
    temp_f30 = M2C_FIELD(arg0, f32 *, 0x84) - (*( f32 *)(void *)&(temp_ret_2));
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFF7FF);
    if (temp_f30 < lbl_11_rodata_CBC) {
        M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) | 0x800);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - temp_f30);
        M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) lbl_11_rodata_CBC;
        temp_r0_2 = M2C_FIELD(arg0, s16 *, 0xF4);
        if (temp_r0_2 != 0x21) {
            if (temp_r0_2 == 0x22) {
                goto block_48;
            }
        } else {
block_48:
            temp_r29_2 = arg0 + 0x228;
            arg_sp40 = M2C_FIELD(&lbl_11_rodata_C34, s32 *, 0);
            arg_sp44 = M2C_FIELD(&lbl_11_rodata_C34, s32 *, 4);
            arg_sp48 = M2C_FIELD(&lbl_11_rodata_C34, s32 *, 8);
            arg_sp30 = M2C_FIELD(&lbl_11_rodata_C40, s32 *, 0);
            arg_sp34 = M2C_FIELD(&lbl_11_rodata_C40, s32 *, 4);
            arg_sp38 = M2C_FIELD(&lbl_11_rodata_C40, s32 *, 8);
            temp_r28 = (((u16) M2C_FIELD(arg0, u16 *, 0x12E) >> 0xBU) & 1) ^ 1;
            fn_8015D214((s32) (arg0 + 0x40));
            fn_8015EA1C(&arg_sp40, &arg_sp40, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
            fn_8015EA1C(&arg_sp30, &arg_sp30, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
            temp_f31 = ((f32) var_r30 * lbl_11_rodata_D50) + var_f31;
            fn_800CC4C0(temp_r29_2, arg0, &arg_sp40, (void *) arg_spB4, (void *) temp_r28, NULL, (void *)1, M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
            fn_800CC4C0(temp_r29_2 + 0xC, arg0, &arg_sp30, (void *) arg_spB4, (void *) temp_r28, NULL, (void *)1, M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
        }
    }
    if ((u32) (M2C_FIELD(arg0, s32 *, 0x100) & 7) == (u32) (fn_801272A4() & 7)) {
        fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x128), 3);
        M2C_FIELD(arg0, f32 *, 0x1BC) = fn_11_418AC(arg0 + 0x80, arg0 + 0x90, M2C_FIELD(arg0, s32 *, 0x1C0), M2C_FIELD(arg0, s32 *, 0x1C4));
    }
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFFDFF);
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + M2C_FIELD(arg0, s32 *, 0x1B0));
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + M2C_FIELD(arg0, s32 *, 0x1B4));
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + M2C_FIELD(arg0, s32 *, 0x1B8));
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (temp_f30 != lbl_11_rodata_CBC) {
            if (M2C_FIELD(arg0, u16 *, 0x12E) & 0x80) {
                goto block_54;
            }
        } else {
block_54:
            temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x12E);
            if (!(temp_r3_2 & 4)) {
                M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (temp_r3_2 | 4);
                temp_r4 = M2C_FIELD(arg0, s16 *, 0xF4);
                if (temp_r4 != 0x2C) {
                    if (temp_r4 == 0x2D) {
                        goto block_57;
                    }
                    goto block_59;
                }
block_57:
                if (M2C_FIELD(arg0, u16 *, 0x12E) & 0x40) {
                    fn_11_3607C(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x80, arg0 + 0x90, 1);
                } else {
block_59:
                    fn_11_3607C(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x80, arg0 + 0x90, 0);
                }
                M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFE);
            }
        }
        if (M2C_FIELD(arg0, u16 *, 0x12E) & 4) {
            M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) lbl_11_rodata_CBC;
            M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) lbl_11_rodata_CBC;
            M2C_FIELD(arg0, s32 *, 0x1B8) = 0;
            M2C_FIELD(arg0, s32 *, 0x1B4) = 0;
            M2C_FIELD(arg0, s32 *, 0x1B0) = 0;
            fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x128));
            fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        }
    } else {
        if (fn_11_3BD3C(arg0, M2C_FIELD(arg0, s32 *, 0x128)) < 0) {
            fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x128));
            fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            return;
        }
        if (M2C_FIELD(arg0, f32 *, 0x84) < lbl_11_rodata_D54) {
            fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x128));
            fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        }
    }
}