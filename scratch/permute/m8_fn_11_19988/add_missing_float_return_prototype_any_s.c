#include "types.h"

extern s32 fn_11_1A580();     /* extern */
extern M2C_UNK fn_11_1A958();                 /* extern */
extern M2C_UNK fn_11_3B74C();                   /* extern */
extern s32 fn_11_3BD3C();                       /* extern */
extern s32 fn_11_3C948(); /* extern */
extern s32 fn_11_3D610();                               /* extern */
extern M2C_UNK fn_11_415E8();      /* extern */
extern s32 fn_11_416B8();                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_bss_10;
__declspec(section ".data") extern M2C_UNK lbl_11_bss_3C;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_D64;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_D70;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_D7C;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_D88;
__declspec(section ".data") extern const f32 lbl_11_rodata_E90;
__declspec(section ".data") extern const f32 lbl_11_rodata_E98;
__declspec(section ".data") extern f32 lbl_11_rodata_EA4;
__declspec(section ".data") extern f32 lbl_11_rodata_EA8;
__declspec(section ".data") extern f32 lbl_11_rodata_ED8;
__declspec(section ".data") extern f32 lbl_11_rodata_EE4;
__declspec(section ".data") extern f32 lbl_11_rodata_EE8;
__declspec(section ".data") extern f32 lbl_11_rodata_F00;
__declspec(section ".data") extern f32 lbl_11_rodata_F04;
__declspec(section ".data") extern f32 lbl_11_rodata_F08;
__declspec(section ".data") extern f32 lbl_11_rodata_F0C;
__declspec(section ".data") extern f32 lbl_11_rodata_F10;
__declspec(section ".data") extern f32 lbl_11_rodata_F14;
__declspec(section ".data") extern f32 lbl_11_rodata_F18;
__declspec(section ".data") extern f32 lbl_11_rodata_F24;
__declspec(section ".data") extern f32 lbl_11_rodata_F28;
__declspec(section ".data") extern f32 lbl_11_rodata_F2C;
__declspec(section ".data") extern f32 lbl_11_rodata_F30;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AF8;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;

void fn_11_19988(u8 *arg0) {
    u8 sp_frame[244] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x40))
#define arg_sp10 (*(f32 *)(sp_frame - 0x30))
#define arg_sp14 (*(M2C_UNK *)(sp_frame - 0x2C))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x28))
#define arg_sp20 (*(M2C_UNK *)(sp_frame - 0x20))
#define arg_sp28 (*(f32 *)(sp_frame - 0x18))
#define arg_sp2C (*(f32 *)(sp_frame - 0x14))
#define arg_sp30 (*(f32 *)(sp_frame - 0x10))
#define arg_sp34 (*(f32 *)(sp_frame - 0xC))
#define arg_sp38 (*(f32 *)(sp_frame - 0x8))
#define arg_sp3C (*(f32 *)(sp_frame - 0x4))
#define arg_sp40 (*(s32 *)(sp_frame + 0x0))
#define arg_sp44 (*(s32 *)(sp_frame + 0x4))
#define arg_sp48 (*(s32 *)(sp_frame + 0x8))
#define arg_sp4C (*(s32 *)(sp_frame + 0xC))
#define arg_sp50 (*(s32 *)(sp_frame + 0x10))
#define arg_sp54 (*(s32 *)(sp_frame + 0x14))
#define arg_sp60 (*(s32 *)(sp_frame + 0x20))
#define arg_sp64 (*(s32 *)(sp_frame + 0x24))
#define arg_sp68 (*(s32 *)(sp_frame + 0x28))
#define arg_sp70 (*(s32 *)(sp_frame + 0x30))
#define arg_sp74 (*(s32 *)(sp_frame + 0x34))
#define arg_sp78 (*(s32 *)(sp_frame + 0x38))
#define arg_sp80 (*(s32 *)(sp_frame + 0x40))
#define arg_sp88 (*(s32 *)(sp_frame + 0x48))
#define arg_sp90 (*(f32 *)(sp_frame + 0x50))
#define arg_sp94 (*(f32 *)(sp_frame + 0x54))
#define arg_sp98 (*(f32 *)(sp_frame + 0x58))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x60))
#define arg_spB0 (*(f32 *)(sp_frame + 0x70))
#define arg_spB4 (*(f32 *)(sp_frame + 0x74))
#define arg_spB8 (*(f32 *)(sp_frame + 0x78))
#define arg_spC0 (*(f32 *)(sp_frame + 0x80))
#define arg_spC4 (*(f32 *)(sp_frame + 0x84))
#define arg_spC8 (*(f32 *)(sp_frame + 0x88))
#define arg_spD0 (*(M2C_UNK *)(sp_frame + 0x90))
#define arg_spE0 (*(M2C_UNK *)(sp_frame + 0xA0))
#define arg_spE4 (*(s16 *)(sp_frame + 0xA4))
#define arg_spE8 (*(M2C_UNK *)(sp_frame + 0xA8))
#define arg_sp114 (*(M2C_UNK *)(sp_frame + 0xD4))
#define arg_sp11C (*(M2C_UNK *)(sp_frame + 0xDC))
#define arg_sp120 (*(f32 *)(sp_frame + 0xE0))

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
    s32 temp_r3_3;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_r28;
    s32 temp_r3_2;
    f32 temp_f28;
    s32 var_r0;
    s32 var_r28;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;

    __typeof__(fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw1;
    __typeof__(fn_80020510(temp_f1_3, temp_f2_2)) __m2c_bw2;
    __typeof__(fn_80065284((u32) &arg_spB0, (u32) &arg_sp114, (u32) arg0, 0x20U, lbl_11_rodata_F14)) __m2c_bw3;
    __typeof__(fn_8015ECE4(temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw4;
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        fn_800FE83C(0, fn_11_3D610(M2C_FIELD(arg0, s32 *, 0x11C)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    }
    fn_8001FDE0(arg0);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x1AC) != 0U) {
        fn_80093B80((u32) (arg0 + 0x2B4), (u32) (arg0 + 0x1DC), (u32) (arg0 + 0x1B0), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
        var_f1 = lbl_11_rodata_F00 * M2C_FIELD(arg0, f32 *, 0x140);
        if (var_f1 < lbl_11_rodata_E90) {
            var_f1 = lbl_11_rodata_E90;
        }
        fn_80094654(var_f1, lbl_11_rodata_F00, M2C_ERROR(/* Read from unset register $f3 */));
    }
    M2C_FIELD(arg0, f32 *, 0x324) = (f32) (M2C_FIELD(arg0, f32 *, 0x324) - (lbl_11_rodata_F04 * lbl_80385B08 * lbl_80385B08));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x324));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0x320));
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + M2C_FIELD(arg0, f32 *, 0x328));
    temp_ret = fn_8001DB04(0U);
    var_f1_2 = (*( f32 *)(void *)&(temp_ret));
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        M2C_FIELD(arg0, f32 *, 0x148) = (f32) lbl_11_rodata_F08;
    } else {
        fn_8015E8A8(&arg_spD0, temp_r3 + 0x80, arg0 + 0x80);
        __m2c_bw1 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        var_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
        M2C_FIELD(arg0, f32 *, 0x148) = var_f1_2;
    }
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) lbl_11_rodata_E98;
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) lbl_11_rodata_E98;
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) lbl_11_rodata_E98;
    fn_80024194((u32) arg0, (u32) &arg_spC0, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A0), f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A0), f32 *, 0xD4));
  temp_f1 = temp_f2 + M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A0), f32 *, 0xD8);
     temp_f2 = M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x88) = temp_f1;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A0), f32 *, 0xD0) = (f32) lbl_11_rodata_E98;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A0), f32 *, 0xD4) = (f32) lbl_11_rodata_E98;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A0), f32 *, 0xD8) = (f32) lbl_11_rodata_E98;
    fn_80024194((u32) M2C_FIELD(arg0, void **, 0x1A0), (u32) &arg_spC0, temp_f1, temp_f2, M2C_ERROR(/* Read from unset register $f3 */));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_spC0);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_spC4);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (temp_f1_2 + arg_spC8);
    if (fn_11_3C948(M2C_FIELD(arg0, s32 *, 0x11C), &arg_sp28, &arg_sp10, &arg_sp14, temp_f1_2) < 0) {
        var_r0 = 1;
    } else {
        temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x88) - arg_sp30;
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x80) - arg_sp28;
        arg_sp3C = temp_f1_3;
        arg_sp34 = temp_f2_2;
        arg_sp38 = lbl_11_rodata_E98;
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        __m2c_bw2 = (fn_80020510(temp_f1_3, temp_f2_2));
        if ((*( f32 *)(void *)&__m2c_bw2) == arg_sp10) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
            temp_f5 = arg_sp34 * arg_sp10;
            temp_f4 = arg_sp38 * arg_sp10;
            temp_f3 = arg_sp3C * arg_sp10;
            temp_f2_3 = arg_sp28 + temp_f5;
            arg_sp34 = temp_f5;
            arg_sp38 = temp_f4;
            arg_sp3C = temp_f3;
            arg_sp28 = temp_f2_3;
            arg_sp2C += temp_f4;
            arg_sp30 += temp_f3;
            M2C_FIELD(arg0, f32 *, 0x80) = temp_f2_3;
            M2C_FIELD(arg0, f32 *, 0x88) = arg_sp30;
        }
    }
    if (!var_r0) {
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) lbl_11_rodata_E98;
        M2C_FIELD(arg0, f32 *, 0x328) = (f32) lbl_11_rodata_E98;
        M2C_FIELD(arg0, f32 *, 0x320) = (f32) lbl_11_rodata_E98;
    }
    fn_80067828(M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x88), lbl_11_rodata_F0C);
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) & 0xFFFE);
    temp_f28 = lbl_11_rodata_E98;
    temp_f29 = lbl_11_rodata_F10;
    var_r28 = 0;
    temp_f30 = lbl_11_rodata_EA8;
    temp_f31 = lbl_11_rodata_F18;
loop_17:
    arg_spB0 = temp_f28;
    arg_spB4 = temp_f29;
    arg_spB8 = temp_f30;
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015EA1C(&arg_spB0, &arg_spB0, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    __m2c_bw3 = (fn_80065284((u32) &arg_spB0, (u32) &arg_sp114, (u32) arg0, 0x20U, lbl_11_rodata_F14));
    if (((*( f32 *)(void *)&__m2c_bw3) > temp_f28) && (arg_sp120 < temp_f31)) {
        M2C_FIELD(arg0, f32 *, 0x140) = temp_f28;
        M2C_FIELD(arg0, f32 *, 0x328) = temp_f28;
        M2C_FIELD(arg0, f32 *, 0x320) = temp_f28;
        fn_8015E8DC(&arg_spB0, &arg_sp11C, M2C_ERROR(/* Read from unset register $r5 */));
        if (arg_spB4 < temp_f28) {
            arg_spB4 = lbl_11_rodata_E98;
        }
        var_r28 += 1;
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_spB0);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_spB4);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_spB8);
        M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) | 1);
        if (var_r28 < 2) {
            goto loop_17;
        }
    }
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x140);
    if ((temp_f0 > lbl_11_rodata_E98) && ((s32) M2C_FIELD(arg0, s32 *, 0x344) == -1)) {
        M2C_FIELD(arg0, s32 *, 0x344) = fn_800911D4(0x1EU, (u32) (arg0 + 0x80), 0U, (u32) arg0, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_E90, lbl_11_rodata_E98);
    } else if (lbl_11_rodata_E98 == temp_f0) {
        temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x344);
        if (temp_r3_2 != -1) {
            M2C_FIELD(arg0, s32 *, 0x344) = fn_80091020((u32) temp_r3_2, lbl_11_rodata_E98);
        }
    }
    temp_f2_4 = M2C_FIELD(arg0, f32 *, 0x34C);
    if (temp_f2_4 > lbl_11_rodata_E98) {
        M2C_FIELD(arg0, f32 *, 0x34C) = (f32) (temp_f2_4 - lbl_80385B08);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x34C) == lbl_11_rodata_E98) {
            M2C_FIELD(arg0, f32 *, 0x34C) = (f32) lbl_11_rodata_E98;
            temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x348);
            if (temp_r3_3 != -1) {
                M2C_FIELD(arg0, s32 *, 0x348) = fn_80091020((u32) temp_r3_3, lbl_11_rodata_E98);
            }
        }
    }
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x140);
    if (temp_f1_4 > lbl_11_rodata_E98) {
        __m2c_bw4 = (fn_8015ECE4(temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        temp_f31_2 = (*( f32 *)(void *)&__m2c_bw4);
        M2C_FIELD(&lbl_11_bss_10, s8 *, 0x20) = 3;
        M2C_FIELD(&lbl_11_bss_10, s16 *, 0x28) = 0x45;
        M2C_FIELD(&lbl_11_bss_10, s8 *, 0x2A) = 4;
        M2C_FIELD(&lbl_11_bss_10, s32 *, 0x24) = 0x770;
        M2C_FIELD(&lbl_11_bss_10, void **, 0) = arg0;
        fn_8015E8DC((u8 *)&lbl_11_bss_10 + 4, arg0 + 0x320, 4);
        M2C_FIELD(&lbl_11_bss_10, f32 *, 4) = (f32) (M2C_FIELD(&lbl_11_bss_10, f32 *, 4) + M2C_FIELD(arg0, f32 *, 0x80));
        M2C_FIELD(&lbl_11_bss_10, f32 *, 8) = (f32) (M2C_FIELD(&lbl_11_bss_10, f32 *, 8) + M2C_FIELD(arg0, f32 *, 0x84));
        M2C_FIELD(&lbl_11_bss_10, f32 *, 0xC) = (f32) (M2C_FIELD(&lbl_11_bss_10, f32 *, 0xC) + M2C_FIELD(arg0, f32 *, 0x88));
        fn_8015E8DC((u8 *)&lbl_11_bss_10 + 0x10, arg0 + 0x320, M2C_ERROR(/* Read from unset register $r5 */));
        M2C_FIELD(&lbl_11_bss_10, f32 *, 0x10) = (f32) (M2C_FIELD(&lbl_11_bss_10, f32 *, 0x10) + M2C_FIELD(&lbl_11_bss_10, f32 *, 4));
        M2C_FIELD(&lbl_11_bss_10, f32 *, 0x14) = (f32) (M2C_FIELD(&lbl_11_bss_10, f32 *, 0x14) + M2C_FIELD(&lbl_11_bss_10, f32 *, 8));
        M2C_FIELD(&lbl_11_bss_10, f32 *, 0x18) = (f32) (M2C_FIELD(&lbl_11_bss_10, f32 *, 0x18) + M2C_FIELD(&lbl_11_bss_10, f32 *, 0xC));
        temp_f2_5 = M2C_FIELD(arg0, f32 *, 0x144);
        if (temp_f2_5 > lbl_11_rodata_E98) {
            M2C_FIELD(arg0, f32 *, 0x144) = (f32) (temp_f2_5 - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x144) < lbl_11_rodata_E98) {
                M2C_FIELD(arg0, f32 *, 0x144) = (f32) lbl_11_rodata_E98;
            }
        } else if (fn_11_1A580(&lbl_11_bss_3C, 0x4000, &arg_spA0) > 0) {
            M2C_FIELD(arg0, f32 *, 0x144) = (f32) lbl_11_rodata_E90;
            fn_8009145C(0x37U, (u32) (arg0 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_E90, lbl_11_rodata_E98);
        }
    }
    arg_sp90 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp94 = temp_f1_5;
    temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp98 = temp_f1_6;
    arg_sp94 = temp_f1_5 + lbl_11_rodata_EA4;
    /* add `extern f32 fn_80066520(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_80066520((u32) &arg_sp90, (u32) &arg_spE0, 0U, 0x20U, temp_f1_6);
    fn_80067728(temp_ret_2, (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    fn_11_415E8(&arg_sp80, arg0 + 0x90, &arg_spE8);
    M2C_FIELD(arg0, s32 *, 0x98) = fn_11_416B8(M2C_FIELD(arg0, s32 *, 0x98), arg_sp88, (s32) (lbl_80385AFC << 6) / 256);
    M2C_FIELD(arg0, s32 *, 0x90) = fn_11_416B8(M2C_FIELD(arg0, s32 *, 0x90), arg_sp80, (s32) (lbl_80385AFC << 6) / 256);
    temp_f2_6 = M2C_FIELD(arg0, f32 *, 0x84) - (*( f32 *)(void *)&(temp_ret_2));
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) & 0xFFFFF7FF);
    if (temp_f2_6 < lbl_11_rodata_E98) {
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - temp_f2_6);
        M2C_FIELD(arg0, f32 *, 0x324) = (f32) lbl_11_rodata_E98;
        M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) | 0x800);
    }
    arg_sp70 = M2C_FIELD(&lbl_11_rodata_D64, s32 *, 0);
    arg_sp74 = M2C_FIELD(&lbl_11_rodata_D64, s32 *, 4);
    arg_sp78 = M2C_FIELD(&lbl_11_rodata_D64, s32 *, 8);
    arg_sp60 = M2C_FIELD(&lbl_11_rodata_D70, s32 *, 0);
    arg_sp64 = M2C_FIELD(&lbl_11_rodata_D70, s32 *, 4);
    arg_sp68 = M2C_FIELD(&lbl_11_rodata_D70, s32 *, 8);
    temp_r28 = (((u16) M2C_FIELD(arg0, u16 *, 0x122) >> 0xBU) & 1) ^ 1;
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015EA1C(&arg_sp70, &arg_sp70, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    fn_8015EA1C(&arg_sp60, &arg_sp60, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if ((M2C_FIELD(arg0, f32 *, 0x140) * lbl_80385AF8) == lbl_11_rodata_F00) {

    }
    if (M2C_FIELD(arg0, u16 *, 0x122) & 0x1000) {

    }
    fn_800CC4C0(arg0 + 0x32C, arg0, &arg_sp70, (void *) arg_spE4, (void *) temp_r28, NULL, (void *)1, M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
    fn_800CC4C0(arg0 + 0x338, arg0, &arg_sp60, (void *) arg_spE4, (void *) temp_r28, NULL, (void *)1, M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
    if (M2C_FIELD(arg0, u16 *, 0x122) & 0x1000) {
        temp_f1_7 = M2C_FIELD(arg0, f32 *, 0x1A8);
        if (temp_f1_7 < lbl_11_rodata_E90) {
            if (temp_f1_7 < lbl_11_rodata_ED8) {
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) ((lbl_11_rodata_F24 * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x84));
            }
            if (lbl_11_rodata_E98 == M2C_FIELD(arg0, f32 *, 0x1A8)) {
  arg_sp50 = M2C_FIELD(&lbl_11_rodata_D7C, s32 *, 4);
   arg_sp4C = M2C_FIELD(&lbl_11_rodata_D7C, s32 *, 0);
                arg_sp54 = M2C_FIELD(&lbl_11_rodata_D7C, s32 *, 8);
                fn_8015D214((s32) (arg0 + 0x40));
                fn_8015EA1C(&arg_sp4C, &arg_sp4C, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
                fn_800D335C((u32) &arg_sp20, 0U, 0U, 0xC1U, (u32) &arg_sp4C, 0U, 0U, 1U, lbl_11_rodata_EA8);
            }
            M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) (M2C_FIELD(arg0, f32 *, 0x1A8) + lbl_80385B08);
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x1A8) == lbl_11_rodata_E90) {
                M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) lbl_11_rodata_E90;
            }
        }
    } else {
        temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x1A8);
        if (temp_f1_8 > lbl_11_rodata_E98) {
            if (temp_f1_8 < lbl_11_rodata_ED8) {
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) ((lbl_11_rodata_F24 * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x84));
            }
            temp_f1_9 = M2C_FIELD(arg0, f32 *, 0x1A8);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (lbl_11_rodata_E90 == temp_f1_9) {
                if (lbl_11_rodata_E90 == temp_f1_9) {
                    arg_sp40 = M2C_FIELD(&lbl_11_rodata_D88, s32 *, 0);
                    arg_sp44 = M2C_FIELD(&lbl_11_rodata_D88, s32 *, 4);
                    arg_sp48 = M2C_FIELD(&lbl_11_rodata_D88, s32 *, 8);
                    fn_8015D214((s32) (arg0 + 0x40));
                    fn_8015EA1C(&arg_sp40, &arg_sp40, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
                    fn_800D335C((u32) &arg_sp18, 0U, 0U, 0xC1U, (u32) &arg_sp40, 0U, 0U, 1U, lbl_11_rodata_EA8);
                }
                M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) (M2C_FIELD(arg0, f32 *, 0x1A8) - lbl_80385B08);
                if (M2C_FIELD(arg0, f32 *, 0x1A8) < lbl_11_rodata_E98) {
                    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) lbl_11_rodata_E98;
                }
            }
        }
    }
    M2C_FIELD(arg0, s32 *, 0x1A4) = (s32) ((lbl_11_rodata_F28 * M2C_FIELD(arg0, f32 *, 0x140) * (f32) lbl_80385AFC * lbl_11_rodata_F2C) + (f32) M2C_FIELD(arg0, s32 *, 0x1A4));
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D840((s32) &lbl_11_rodata_EE8, (s32) &lbl_11_rodata_EE4, (s32) &lbl_11_rodata_E98);
    fn_8015D25C(arg0 + 0x160);
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        if (!(M2C_FIELD(arg0, u16 *, 0x122) & 2)) {
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFE);
            M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) | 2);
            M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_11_rodata_E98;
            fn_11_1A958(arg0, &lbl_11_rodata_E98);
            fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x11C));
            fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        }
    } else {
        if (fn_11_3BD3C(arg0, M2C_FIELD(arg0, s32 *, 0x11C)) < 0) {
            fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x11C));
            fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            return;
        }
        if (M2C_FIELD(arg0, f32 *, 0x84) < lbl_11_rodata_F30) {
            fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x11C));
            fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        }
    }
}
