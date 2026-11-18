#include "types.h"

extern u32 fn_8011497C(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_83C;
__declspec(section ".data") extern f32 lbl_12_rodata_864;
__declspec(section ".data") extern const f32 lbl_12_rodata_870;
__declspec(section ".data") extern f32 lbl_12_rodata_874;
__declspec(section ".data") extern f32 lbl_12_rodata_87C;
__declspec(section ".data") extern f64 lbl_12_rodata_898;
__declspec(section ".data") extern f32 lbl_12_rodata_8A4;
__declspec(section ".data") extern f32 lbl_12_rodata_8B4;
__declspec(section ".data") extern f32 lbl_12_rodata_8B8;
__declspec(section ".data") extern f32 lbl_12_rodata_8BC;
__declspec(section ".data") extern f32 lbl_12_rodata_8C0;
__declspec(section ".data") extern f32 lbl_12_rodata_8C4;
__declspec(section ".data") extern f32 lbl_12_rodata_8C8;
__declspec(section ".data") extern f64 lbl_12_rodata_8D0;
__declspec(section ".data") extern f32 lbl_12_rodata_8D8;
__declspec(section ".data") extern f32 lbl_12_rodata_8DC;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_12_13C50(u32 arg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))

    f32 temp_f1;
    f32 temp_f31;
    f32 temp_f31_2;
    s16 temp_r4;
    u16 temp_r3_4;
    u16 temp_r3_5;
    u32 temp_r3_2;
    u32 temp_r3_6;
    u32 temp_ret;
    u8 temp_r0;
    u8 *temp_r3;
    u8 *temp_r3_3;

    fn_8001DA20(0U, (u32) &arg_sp40);
    fn_80122B14(arg0);
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) != 1) {
        goto block_27;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1F9) == 0) {
        goto block_3;
    }
    M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) (M2C_FIELD(arg0, s16 *, 0x1E0) * -1);
block_3:
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x1F8);
    if ((s32) temp_r0 == 1) {
        goto block_12;
    }
    if ((s32) temp_r0 >= 1) {
        goto block_7;
    }
    if ((s32) temp_r0 >= 0) {
        goto block_9;
    }
    goto block_24;
block_7:
    if ((s32) temp_r0 >= 3) {
        goto block_24;
    }
    goto block_23;
block_9:
    fn_8015E8A8(&arg_sp40, &arg_sp40, arg0 + 0x80);
    __m2c_bw1 = (fn_8015ECE4());
    temp_f31 = (*( f32 *)(void *)&__m2c_bw1);
    fn_8015E904(&arg_sp30, &arg_sp40);
    if (!(temp_f31 > lbl_12_rodata_8B4)) {
        goto block_11;
    }
    fn_800315D8(arg0 + 0x110, (u32) &arg_sp30, 0x1AEU, lbl_12_rodata_8B8);
    temp_r3 = (unsigned char *) (arg0 + 0x110);
    fn_8015E904(temp_r3, temp_r3);
    goto block_24;
block_11:
    M2C_FIELD(arg0, u8 *, 0x1F8) = 1U;
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_870;
    arg_sp20 = M2C_FIELD(&lbl_12_rodata_83C, s32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_12_rodata_83C, s32 *, 4);
    arg_sp28 = M2C_FIELD(&lbl_12_rodata_83C, s32 *, 8);
    fn_80123C54(arg0, arg0 + 0x40, (u32) &arg_sp20, 0U, 1U, lbl_12_rodata_8BC);
    M2C_FIELD(arg0, u32 *, 0x1F4) = fn_800911D4(0x1DU, arg0 + 0x80, 0U, 0U, lbl_12_rodata_87C, lbl_12_rodata_870);
    goto block_24;
block_12:
    fn_8015E8A8(&arg_sp40, &arg_sp40, arg0 + 0x80);
    __m2c_bw2 = (fn_8015ECE4());
    temp_f31_2 = (*( f32 *)(void *)&__m2c_bw2);
    fn_8015E904(&arg_sp30, &arg_sp40);
    if (!(((M2C_FIELD(arg0, f32 *, 0x118) * arg_sp38) + ((M2C_FIELD(arg0, f32 *, 0x110) * arg_sp30) + (M2C_FIELD(arg0, f32 *, 0x114) * arg_sp34))) < lbl_12_rodata_8C0)) {
        goto block_15;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((lbl_12_rodata_864 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x180));
    if (!(M2C_FIELD(arg0, f32 *, 0x180) <= lbl_12_rodata_870)) {
        goto block_15;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (lbl_12_rodata_8C4 * lbl_80385B08);
block_15:
    if (!(temp_f31_2 > lbl_12_rodata_8A4)) {
        goto block_22;
    }
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x800);
    temp_r4 = M2C_FIELD(arg0, s16 *, 0x1E0);
    M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) ((lbl_12_rodata_8C8 * lbl_80385B08) + (f32) temp_r4);
    /* add `extern f32 fn_8011497C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8011497C(&lbl_12_rodata_898, temp_r4, &lbl_80385B08, &lbl_12_rodata_8C8, lbl_80385B08, lbl_12_rodata_8C8);
    temp_r3_2 = temp_ret;
    if (temp_r3_2 == 0) {
        goto block_20;
    }
    __m2c_bw3 = (fn_8015ECE4((*( f32 *)(void *)&(temp_ret))));
    if (!(fabs((*( f32 *)(void *)&__m2c_bw3)) > (f32) lbl_12_rodata_8D0)) {
        goto block_19;
    }
    fn_80030E34((u32) &arg_sp30, arg0 + 0x80, temp_r3_2, (u32) &arg_sp40, M2C_FIELD(arg0, f32 *, 0x180) / lbl_12_rodata_874);
    goto block_21;
block_19:
    arg_sp30 = M2C_FIELD(arg0, f32 *, 0x110);
    arg_sp34 = M2C_FIELD(arg0, f32 *, 0x114);
    arg_sp38 = M2C_FIELD(arg0, f32 *, 0x118);
    goto block_21;
block_20:
    arg_sp30 = M2C_FIELD(arg0, f32 *, 0x110);
    arg_sp34 = M2C_FIELD(arg0, f32 *, 0x114);
    arg_sp38 = M2C_FIELD(arg0, f32 *, 0x118);
block_21:
    fn_800315D8(arg0 + 0x110, (u32) &arg_sp30, 0x2F8U, lbl_12_rodata_8D8);
    temp_r3_3 = (unsigned char *) (arg0 + 0x110);
    fn_8015E904(temp_r3_3, temp_r3_3);
    goto block_24;
block_22:
    M2C_FIELD(arg0, u8 *, 0x1F8) = 2U;
    goto block_24;
block_23:
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x800);
    M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) ((lbl_12_rodata_8C8 * lbl_80385B08) + (f32) M2C_FIELD(arg0, s16 *, 0x1E0));
block_24:
    temp_r3_4 = M2C_FIELD(arg0, u16 *, 0x100);
    if (temp_r3_4 & 0x100) {
        goto block_27;
    }
    if (!(temp_r3_4 & 0x800)) {
        goto block_27;
    }
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (temp_r3_4 | 0x4000);
    M2C_FIELD(arg0, u8 *, 0x1F8) = 2U;
block_27:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1F9) == 0) {
        goto block_29;
    }
    M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) (M2C_FIELD(arg0, s16 *, 0x1E0) * -1);
block_29:
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        goto block_35;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x1F8) < 1U) {
        goto block_33;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((lbl_12_rodata_8DC * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x180));
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x1F0);
    if (!(M2C_FIELD(arg0, f32 *, 0x180) > temp_f1)) {
        goto block_33;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = temp_f1;
block_33:
    fn_8015E8DC(&arg_sp10, arg0 + 0x110);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp10);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp14);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp18);
    fn_80123F20(arg0 + 0x90, arg0 + 0x110);
    if (fn_80124060((s32) arg0, arg0 + 0x80, 0x3F) == 0) {
        goto block_35;
    }
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x6000);
    M2C_FIELD(arg0, u8 *, 0x1F8) = 2U;
block_35:
    temp_r3_5 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(temp_r3_5 & 0x4000)) {
        goto block_43;
    }
    if (!(temp_r3_5 & 0x2000)) {
        goto block_42;
    }
    temp_r3_6 = M2C_FIELD(arg0, u32 *, 0x1F4);
    if ((s32) temp_r3_6 < 0) {
        goto block_39;
    }
    fn_80091020(temp_r3_6, lbl_12_rodata_870);
    M2C_FIELD(arg0, u32 *, 0x1F4) = -1U;
block_39:
    fn_80123D9C(arg0 + 0x80, M2C_FIELD(arg0, u32 *, 0xA8), 0x46U, 0x18U);
    fn_80121C0C(arg0 + 0x70, arg0 + 0x110, 0xAU);
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1F9) == 0) {
        goto block_42;
    }
    if (M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        goto block_42;
    }
    fn_80121A08(arg0 + 0x80, 0x18);
block_42:
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_43:
    return;
}
