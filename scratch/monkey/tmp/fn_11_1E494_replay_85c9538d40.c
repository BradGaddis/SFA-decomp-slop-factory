#include "types.h"

extern M2C_UNK fn_11_3607C(); /* extern */
extern M2C_UNK fn_11_3B74C();                   /* extern */
extern s32 fn_11_3BD3C();                       /* extern */
extern M2C_UNK fn_11_3C3DC();                /* extern */
extern s32 fn_11_3D610();                               /* extern */
extern f32 fn_11_415E8();         /* extern */
extern M2C_UNK fn_11_420F8(); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_101C;
__declspec(section ".data") extern f32 lbl_11_rodata_1020;
__declspec(section ".data") extern f32 lbl_11_rodata_1024;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_FB8;
__declspec(section ".data") extern f32 lbl_11_rodata_FD4;
__declspec(section ".data") extern f32 lbl_11_rodata_FD8;
__declspec(section ".data") extern f32 lbl_11_rodata_FE4;
__declspec(section ".data") extern f32 lbl_11_rodata_FFC;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_11_1E494(u8 *arg0) {
    f32 __m2c_bw1;
    u32 saved_reg_r29;
    u8 sp_frame[80] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp44 (*(s16 *)(sp_frame + 0x24))
#define arg_sp48 (*(M2C_UNK *)(sp_frame + 0x28))

    f32 *var_r3;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f31;
    f32 var_f1;
    s16 var_r29;
    s32 temp_r3;
    s32 var_r27;
    u32 temp_r3_2;
    u32 temp_r5;
    u32 temp_ret;
    u8 *var_r27_2;

    var_r29 = saved_reg_r29;
    temp_r3 = fn_11_3D610(M2C_FIELD(arg0, s32 *, 0x11C));
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        goto block_2;
    }
    fn_800FE83C(0, temp_r3);
block_2:
    fn_8001FDE0(arg0);
    fn_11_3C3DC(arg0, arg0 + 0x1F0);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) - (lbl_11_rodata_101C * lbl_80385B08 * lbl_80385B08));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x144));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0x140));
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (temp_f2 + M2C_FIELD(arg0, f32 *, 0x148));
    fn_11_420F8(arg0 + 0xD0, &lbl_11_rodata_FE4, &lbl_80385B08, lbl_11_rodata_FE4, temp_f2, lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0xD4));
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x88);
    temp_f1 = temp_f2_2 + M2C_FIELD(arg0, f32 *, 0xD8);
    M2C_FIELD(arg0, f32 *, 0x88) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) lbl_11_rodata_FD4;
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) lbl_11_rodata_FD4;
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) lbl_11_rodata_FD4;
    fn_80024194((u32) arg0, (u32) &arg_sp30, temp_f1, temp_f2_2);
    fn_11_420F8(&arg_sp30, &lbl_11_rodata_FE4, (*( f32 * *)(void *)&(lbl_11_rodata_FE4)));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp30);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp34);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp38);
    fn_80067828(M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x88), lbl_11_rodata_1020);
    temp_f31 = lbl_11_rodata_FD4;
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) & 0xFFFFFF7F);
    var_r27 = 0;
loop_3:
    arg_sp20 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp24 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp28 = M2C_FIELD(arg0, f32 *, 0x88);
    __m2c_bw1 = (fn_80065284((u32) &arg_sp20, (u32) &arg_sp40, 0U, 0x20U, lbl_11_rodata_FFC));
    if (!((*( f32 *)(void *)&__m2c_bw1) >= temp_f31)) {
        goto block_5;
    }
    fn_8015E8DC(&arg_sp20, &arg_sp48);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp20);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp24);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp28);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) lbl_11_rodata_FD4;
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) | 0x80);
    var_r29 = arg_sp44;
block_5:
    var_r27 += 1;
    if (var_r27 < 2) {
        goto loop_3;
    }
    var_r27_2 = NULL;
    arg_sp10 = M2C_FIELD(&lbl_11_rodata_FB8, f32 *, 0);
    arg_sp14 = M2C_FIELD(&lbl_11_rodata_FB8, f32 *, 4);
    arg_sp18 = M2C_FIELD(&lbl_11_rodata_FB8, f32 *, 8);
    arg_sp10 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp14 = M2C_FIELD(arg0, f32 *, 0x84) - lbl_11_rodata_FE4;
    arg_sp18 = M2C_FIELD(arg0, f32 *, 0x88);
    if (M2C_FIELD(arg0, u16 *, 0x122) & 0x80) {
        goto block_8;
    }
    var_r27_2 = (void *)1U;
block_8:
    fn_800CC4C0(arg0 + 0x3B4, arg0, &arg_sp10, (void *) var_r29, var_r27_2, NULL, NULL, ((s32)0));
    var_r3 = &lbl_11_rodata_FD4;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x184);
    if (!(temp_f0 > lbl_11_rodata_FD4)) {
        goto block_11;
    }
    if ((f32 *) M2C_FIELD(arg0, f32 **, 0x3B0) != (f32 *)-1) {
        goto block_15;
    }
    var_r3 = (float *) (fn_800911D4(0x29U, (u32) (arg0 + 0x80), 0U, (u32) arg0, lbl_11_rodata_FD8, lbl_11_rodata_FD4));
    M2C_FIELD(arg0, f32 **, 0x3B0) = var_r3;
    goto block_15;
block_11:
    if (lbl_11_rodata_FD4 == temp_f0) {
        goto block_13;
    }
    if (var_r27_2 != (void *)1U) {
        goto block_15;
    }
block_13:
    var_r3 = M2C_FIELD(arg0, f32 **, 0x3B0);
    if (var_r3 == (f32 *)-1) {
        goto block_15;
    }
    var_r3 = (float *) (fn_80091020((u32) var_r3, lbl_11_rodata_FD4));
    M2C_FIELD(arg0, f32 **, 0x3B0) = var_r3;
block_15:
    fn_80067728((u32) var_r3);
    var_f1 = fn_11_415E8(arg0 + 0x160, arg0 + 0x90, &arg_sp48);
    if ((u16) M2C_FIELD(arg0, u16 *, 0x1E4) == 0) {
        goto block_22;
    }
    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x13C);
    var_f1 = lbl_11_rodata_FD4;
    if (!(temp_f2_3 > var_f1)) {
        goto block_19;
    }
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (temp_f2_3 - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x13C) < var_f1)) {
        goto block_22;
    }
    M2C_FIELD(arg0, f32 *, 0x13C) = var_f1;
    goto block_22;
block_19:
    if ((u32) M2C_FIELD(arg0, u32 *, 0x104) != 6U) {
        goto block_22;
    }
    M2C_FIELD(arg0, f32 *, 0x1C0) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x1C4) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x1C8) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    temp_ret = fn_80025494((u32) (arg0 + 0x1BC), var_f1);
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    if (temp_ret <= 0) {
        goto block_22;
    }
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) lbl_11_rodata_FD8;
block_22:
    temp_r5 = M2C_FIELD(arg0, u32 *, 0x188);
    if (temp_r5 == 0) {
        goto block_27;
    }
    temp_r3_2 = M2C_FIELD(arg0, u32 *, 0x1B4);
    if (temp_r3_2 == 0U) {
        goto block_25;
    }
    fn_800940CC(temp_r3_2 + 0x38, (u32) (arg0 + 0x18C), temp_r5, var_f1);
    goto block_26;
block_25:
    fn_800940CC((u32) (arg0 + 0x230), (u32) (arg0 + 0x18C), temp_r5, var_f1);
block_26:
    fn_80094654(lbl_11_rodata_FD8);
block_27:
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        goto block_29;
    }
    fn_11_3607C(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s16 *, 0xF4), arg0 + 0x80, arg0 + 0x90, 0);
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFE);
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x11C));
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_29:
    if (fn_11_3BD3C(arg0, M2C_FIELD(arg0, s32 *, 0x11C)) >= 0) {
        goto block_31;
    }
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x11C));
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_31:
    if (!(M2C_FIELD(arg0, f32 *, 0x84) < lbl_11_rodata_1024)) {
        goto block_33;
    }
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x11C));
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_33:
    return;
}
