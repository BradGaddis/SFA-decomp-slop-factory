#include "types.h"

M2C_UNK fn_11_3607C(s32, s16, void *, void *, M2C_UNK); /* extern */
M2C_UNK fn_11_38D38(s32, M2C_UNK);                  /* extern */
M2C_UNK fn_11_3B74C(void *, s32);                   /* extern */
s32 fn_11_3BD3C(void *, s32);                       /* extern */
s32 fn_11_3D610(s32);                               /* extern */
f32 fn_11_418AC(void *, void *, s32, s32);          /* extern */
u8 fn_11_41D64(void *, s32 *, void *, s32, s32, M2C_UNK *); /* extern */
M2C_UNK fn_11_41E04(M2C_UNK *, s32, void *);        /* extern */
M2C_UNK fn_11_420F8(f32 *, f32 *, f32);             /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_1190;
__declspec(section ".data") extern f32 lbl_11_rodata_11AC;
__declspec(section ".data") extern f32 lbl_11_rodata_11B0;
__declspec(section ".data") extern f32 lbl_11_rodata_11B4;
__declspec(section ".data") extern f32 lbl_11_rodata_11BC;
__declspec(section ".data") extern f32 lbl_11_rodata_11F0;
__declspec(section ".data") extern f32 lbl_11_rodata_1204;
__declspec(section ".data") extern f32 lbl_11_rodata_1208;
__declspec(section ".data") extern f32 lbl_11_rodata_120C;
__declspec(section ".data") extern f32 lbl_11_rodata_1210;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

extern M2C_UNK arg_sp68;
extern M2C_UNK arg_sp64;
extern M2C_UNK arg_sp24;
extern M2C_UNK arg_sp28;
extern M2C_UNK arg_sp30;
extern M2C_UNK arg_sp34;
extern M2C_UNK arg_sp1C;
void fn_11_26A44(u8 *arg0, void *arg_sp0, M2C_UNK arg_sp10, s16 arg_sp18, s32 arg_sp20, f32 arg_sp2C, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48, f32 arg_sp50, f32 arg_sp54, f32 arg_sp58, f32 arg_sp60, M2C_UNK arg_sp70, M2C_UNK arg_sp80, M2C_UNK arg_sp88, f32 arg_sp8C, M2C_UNK arg_sp94, M2C_UNK arg_spB4, M2C_UNK arg_spBC) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f5;
    f32 var_f0;
    s32 temp_cr0_eq;
    s32 temp_r30;
    u16 temp_r0;
    u16 temp_r3;
    u16 temp_r3_4;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_ret_2;
    u8 temp_ret;

extern u8 sp[];
    u32 saved_reg_lr;
    u32 saved_reg_f31;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    M2C_FIELD(sp + (-0x110 - ((s32) sp & 0xF)), M2C_UNK *, 0) = (int) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    temp_r30 = fn_11_3D610(M2C_FIELD(arg0, s32 *, 0x128));
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        fn_800FE83C(0, temp_r30, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    }
    if ((temp_r30 == 1) || (temp_r30 == 3)) {
        fn_11_41E04(&arg_sp70, M2C_FIELD(arg0, s32 *, 0xC0), arg0 + 0x40);
        fn_8010A61C((s32) &arg_sp70, (s32) arg0, M2C_ERROR(/* Read from unset register $r5 */));
    }
    fn_8001FDE0(arg0);
    if (M2C_FIELD(arg0, u16 *, 0x12E) & 0x2000) {
        M2C_FIELD(arg0, f32 *, 0x1CC) = (f32) (M2C_FIELD(arg0, f32 *, 0x1CC) - lbl_11_rodata_11F0);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x1CC) == lbl_11_rodata_11B0) {
            M2C_FIELD(arg0, f32 *, 0x1CC) = (f32) lbl_11_rodata_11B0;
            M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFDFFF);
        }
    }
    temp_r0 = M2C_FIELD(arg0, u16 *, 0x158);
    if ((temp_r0 != 0) && (temp_r0 == 0x53)) {
        arg_sp60 = fn_8015F068(M2C_FIELD(arg0, s32 *, 0x94));
        arg_sp68 = fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x94));
        fn_8015E8DC(&arg_sp60, &arg_sp60, M2C_ERROR(/* Read from unset register $r5 */));
        arg_sp64 = lbl_11_rodata_11B4;
        fn_8015E874(arg0 + 0x134, arg0 + 0x80, &arg_sp60);
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x1E4);
        if (temp_f2 > lbl_11_rodata_11B0) {
            M2C_FIELD(arg0, f32 *, 0x1E4) = (f32) (temp_f2 - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x1E4) < lbl_11_rodata_11B0) {
                M2C_FIELD(arg0, f32 *, 0x1E4) = (f32) lbl_11_rodata_11B0;
            }
        } else if (fn_80025494((u32) (arg0 + 0x130), lbl_11_rodata_11B0) > 0) {
            M2C_FIELD(arg0, f32 *, 0x1E4) = (f32) lbl_11_rodata_11B4;
        }
    }
    temp_r3 = (unsigned short) ((float *) (M2C_FIELD(arg0, u16 *, 0x12E)));
    if ((temp_r3 & 0x40) && (temp_r3 & 0x1000)) {
        fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x33U, (u32) (arg0 + 0x1D0), 0U, 0U, 1U, lbl_11_rodata_1204);
        M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFEFFF);
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x12E) & 4)) {
        M2C_FIELD(arg0, f32 *, 0x1A4) = (float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((float *) ((f32) (M2C_FIELD(arg0, f32 *, 0x1A4) - (lbl_11_rodata_1208 * lbl_80385B08 * lbl_80385B08))))))))))))))));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x1A4));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0x1A0));
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + M2C_FIELD(arg0, f32 *, 0x1A8));
    }
    fn_11_420F8(arg0 + 0xD0, &(float *) (float *) (float *) (float *) (float *) (float *) (float *) (float *) (float *) (float *) (float *) (float *) lbl_11_rodata_11AC, (float *) lbl_11_rodata_11AC);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0xD4));
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x88);
    temp_f1 = temp_f2_2 + M2C_FIELD(arg0, f32 *, 0xD8);
    M2C_FIELD(arg0, f32 *, 0x88) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) lbl_11_rodata_11B0;
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) lbl_11_rodata_11B0;
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) lbl_11_rodata_11B0;
    fn_80024194((u32) arg0, (u32) &arg_sp50, temp_f1, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */));
    fn_11_420F8(&arg_sp50, &lbl_11_rodata_11AC, lbl_11_rodata_11AC);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp50);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp54);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp58);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp40 = temp_f1_2;
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp44 = temp_f5;
    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp48 = temp_f2_3;
    arg_sp44 = temp_f5 + (lbl_11_rodata_11AC + M2C_FIELD(arg0, f32 *, 0x1E0));
    fn_80067828(temp_f1_2, temp_f2_3, lbl_11_rodata_11BC);
    temp_cr0_eq = M2C_BITWISE(f32, fn_80065284((u32) &arg_sp40, (u32) &arg_spB4, 0U, 0x20U, M2C_FIELD(arg0, f32 *, 0x1E0))) == lbl_11_rodata_11B0;
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFFF7F);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_cr0_eq != 0) {
        fn_8015E8DC(&arg_sp40, &arg_spBC, M2C_ERROR(/* Read from unset register $r5 */));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp40);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp44);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp48);
        M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) | 0x80);
    }
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFFBFF);
    arg_sp20 = M2C_FIELD(&lbl_11_rodata_1190, s32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_11_rodata_1190, s32 *, 4);
    arg_sp28 = M2C_FIELD(&lbl_11_rodata_1190, s32 *, 8);
    temp_ret = fn_11_41D64(arg0 + 0x80, &arg_sp20, arg0 + 0x40, M2C_FIELD(&lbl_11_rodata_1190, s32 *, 4), M2C_FIELD(&lbl_11_rodata_1190, s32 *, 0), &lbl_11_rodata_1190);
    temp_f1_3 = M2C_BITWISE(f32, temp_ret);
    if (temp_ret == 0) {
        M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) | 0x400);
    }
    temp_r5 = M2C_FIELD(arg0, u32 *, 0x1E8);
    if (temp_r5 != 0) {
        temp_r3_2 = M2C_FIELD(arg0, u32 *, 0x214);
        if (temp_r3_2 != 0U) {
            fn_800940CC(temp_r3_2 + 0x38, (u32) (arg0 + 0x1EC), temp_r5, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
        } else {
            fn_800940CC((u32) (arg0 + 0x21C), (u32) (arg0 + 0x1EC), temp_r5, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
        }
        fn_80094654(lbl_11_rodata_11B4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    }
    arg_sp2C = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp30 = temp_f1_4;
    temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp34 = temp_f1_5;
    arg_sp30 = temp_f1_4 + lbl_11_rodata_11B4;
    temp_ret_2 = fn_80066520((u32) &arg_sp2C, (u32) &arg_sp80, 0U, 0x20U, temp_f1_5);
    temp_r3_3 = temp_ret_2;
    temp_r4 = (u32) (u64) temp_ret_2;
    temp_f31 = M2C_BITWISE(f32, temp_ret_2);
    M2C_FIELD(arg0, f32 *, 0x1DC) = arg_sp8C;
    fn_80067728(temp_r3_3, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp1C = (s16) M2C_FIELD(arg0, s32 *, 0x98);
    fn_8008DFAC((s32) M2C_FIELD(arg0, s16 *, 0x12C), (s32) &arg_sp94, (s32) &arg_sp88, (s32) &arg_sp18, 0);
    M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) & 0xFFFFF7FF);
    temp_f31_2 = M2C_FIELD(arg0, f32 *, 0x84) - temp_f31;
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        var_f0 = lbl_11_rodata_120C;
    } else {
        var_f0 = lbl_11_rodata_11B0;
    }
    if (temp_f31_2 < var_f0) {
        M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (M2C_FIELD(arg0, u16 *, 0x12E) | 0x800);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - (temp_f31_2 - var_f0));
        M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) lbl_11_rodata_11B0;
    }
    if ((u32) (M2C_FIELD(arg0, s32 *, 0x100) & 7) == (u32) (fn_801272A4() & 7)) {
        fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x128), 3);
        M2C_FIELD(arg0, f32 *, 0x1BC) = fn_11_418AC(arg0 + 0x80, arg0 + 0x90, M2C_FIELD(arg0, s32 *, 0x1C0), M2C_FIELD(arg0, s32 *, 0x1C4));
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + M2C_FIELD(arg0, s32 *, 0x1B0));
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + M2C_FIELD(arg0, s32 *, 0x1B4));
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + M2C_FIELD(arg0, s32 *, 0x1B8));
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if ((temp_f31_2 == lbl_11_rodata_11B0) || (M2C_FIELD(arg0, u16 *, 0x12E) & 0x80)) {
            temp_r3_4 = M2C_FIELD(arg0, u16 *, 0x12E);
            if (!(temp_r3_4 & 4)) {
                M2C_FIELD(arg0, u16 *, 0x12E) = (u16) (temp_r3_4 | 4);
                fn_11_3607C(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s16 *, 0xF4), arg0 + 0x80, arg0 + 0x90, 0);
                M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFE);
            }
        }
        if (M2C_FIELD(arg0, u16 *, 0x12E) & 4) {
            M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) lbl_11_rodata_11B0;
            M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) lbl_11_rodata_11B0;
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
        if (M2C_FIELD(arg0, f32 *, 0x84) < lbl_11_rodata_1210) {
            fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x128));
            fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        }
    }
}
