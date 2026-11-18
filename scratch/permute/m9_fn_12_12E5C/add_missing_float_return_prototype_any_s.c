#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern const f32 lbl_12_rodata_870;
__declspec(section ".data") extern f32 lbl_12_rodata_8A4;
extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80385B08;

void fn_12_12E5C(u8 *arg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f4;
    f32 var_f1;
    s32 temp_r3;
    s32 temp_r3_2;
    u32 *temp_r4;
    u32 temp_r4_2;
    u32 temp_ret;

    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if ((u32) M2C_FIELD((u32) arg0, u32 *, 0xFC) != (u32) temp_r4) {
        goto block_2;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x100) == (u32) *temp_r4) {
        goto block_3;
    }
block_2:
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_3:
    var_f1 = (f32) ((M2C_FIELD(arg0, s32 *, 0xF4) << 0x10) / 360);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) ((lbl_80385B08 * var_f1) + (f32) M2C_FIELD(arg0, s32 *, 0x94));
    if ((s32) M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), s32 *, 0x34) == 0) {
        goto block_17;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xF9) != 0) {
        goto block_6;
    }
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) M2C_FIELD(arg0, f32 *, 0xF0);
    goto block_8;
block_6:
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) -((M2C_FIELD(arg0, f32 *, 0xF0) * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xEC));
    if (!(M2C_FIELD(arg0, f32 *, 0xEC) <= lbl_12_rodata_870)) {
        goto block_8;
    }
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) lbl_12_rodata_870;
block_8:
    temp_f4 = M2C_FIELD(arg0, f32 *, 0xEC);
    if (!(temp_f4 > lbl_12_rodata_870)) {
        goto block_10;
    }
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + (M2C_FIELD(arg0, f32 *, 0xE0) * temp_f4));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + (M2C_FIELD(arg0, f32 *, 0xE4) * temp_f4));
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + (M2C_FIELD(arg0, f32 *, 0xE8) * temp_f4));
block_10:
    fn_8001DA20(0U, (u32) &arg_sp10);
    temp_f2 = arg_sp14;
    temp_f1 = arg_sp18;
    arg_sp10 -= M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp14 = temp_f2 - M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp18 = temp_f1 - M2C_FIELD(arg0, f32 *, 0x88);
    /* add `extern f32 fn_8015ECE4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8015ECE4(temp_f1, temp_f2);
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    temp_r4_2 = (u32) (u64) temp_ret;
    if (!(var_f1 > lbl_12_rodata_8A4)) {
        goto block_15;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xF8) != 0) {
        goto block_15;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r3 < 0) {
        goto block_14;
    }
    fn_80067A14((u32) temp_r3, temp_r4_2);
    M2C_FIELD(arg0, u16 *, 0xC8) = (u16) (M2C_FIELD(arg0, u16 *, 0xC8) & 0xFFFFDFFF);
block_14:
    __m2c_bw1 = (fn_80124060((s32) arg0, (s32) (arg0 + 0x80), 0x41));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_17;
block_15:
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r3_2 < 0) {
        goto block_17;
    }
    __m2c_bw2 = (fn_800679D4((u32) temp_r3_2, temp_r4_2));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    M2C_FIELD(arg0, u16 *, 0xC8) = (u16) (M2C_FIELD(arg0, u16 *, 0xC8) | 0x2000);
block_17:
    fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x120), (u32) (arg0 + 0x138), (u32) (arg0 + 0x110), 0U, 6U, 0U, var_f1);
    return;
}
