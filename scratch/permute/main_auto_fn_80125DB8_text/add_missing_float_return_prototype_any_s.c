#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A8B0;
extern const f32 lbl_8038A8B8;
extern const f32 lbl_8038A8C8;
extern const f32 lbl_8038A8CC;
extern const f32 lbl_8038A8D0;
extern const f32 lbl_8038A8D4;
extern const f32 lbl_8038A8D8;
extern const f32 lbl_8038A8DC;
extern const f32 lbl_8038A8E0;

u32 fn_80125DB8(u32 arg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(s16 *)(sp_frame - 0x8))
#define arg_sp1C (*(u16 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))

    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    u16 temp_r3_2;
    u16 var_r3;
    u8 temp_r0;
    u8 *temp_r3;

    fn_801243BC(arg0 + 0xE8);
    if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x4000)) {
        goto block_2;
    }
    M2C_FIELD(arg0, u8 *, 0x16C) = 3U;
block_2:
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x16C);
    if ((s32) temp_r0 == 1) {
        goto block_9;
    }
    if ((s32) temp_r0 >= 1) {
        goto block_16;
    }
    if ((s32) temp_r0 >= 0) {
        goto block_7;
    }
    goto block_16;
block_7:
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x11C) >= lbl_8038A8CC)) {
        goto block_18;
    }
    M2C_FIELD(arg0, u8 *, 0x16C) = 1U;
    goto block_18;
block_9:
    fn_8001DA20(0U, (u32) &arg_sp30);
    fn_8015E8A8(&arg_sp30, &arg_sp30, arg0 + 0x80);
  __m2c_bw1 = (fn_8015ECE4());
   temp_f31 = (*( f32 *)(void *)&__m2c_bw1);
    fn_8015E904(arg0 + 0x150, &arg_sp30);
    if (!(((M2C_FIELD(arg0, f32 *, 0x118) * M2C_FIELD(arg0, f32 *, 0x158)) + ((M2C_FIELD(arg0, f32 *, 0x110) * M2C_FIELD(arg0, f32 *, 0x150)) + (M2C_FIELD(arg0, f32 *, 0x114) * M2C_FIELD(arg0, f32 *, 0x154)))) < lbl_8038A8D0)) {
        goto block_12;
    }
    M2C_FIELD(arg0, f32 *, 0x15C) = (f32) -((lbl_8038A8D4 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x15C));
    if (!(M2C_FIELD(arg0, f32 *, 0x15C) <= lbl_8038A8B0)) {
        goto block_12;
    }
    M2C_FIELD(arg0, f32 *, 0x15C) = (f32) (lbl_8038A8D8 * lbl_80385B08);
block_12:
    if (!(temp_f31 > lbl_8038A8DC)) {
        goto block_15;
    }
    __m2c_bw2 = (fn_80068B94(0U));
    if (!(temp_f31 < (*( f32 *)(void *)&__m2c_bw2))) {
        goto block_15;
    }
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x110);
    temp_r3 = (unsigned char *) (arg0 + 0x110);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_8038A8E0 * lbl_80385B08 * (M2C_FIELD(arg0, f32 *, 0x150) - temp_f3)) + temp_f3);
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x114);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((lbl_8038A8E0 * lbl_80385B08 * (M2C_FIELD(arg0, f32 *, 0x154) - temp_f3_2)) + temp_f3_2);
    temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x118);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) ((lbl_8038A8E0 * lbl_80385B08 * (M2C_FIELD(arg0, f32 *, 0x158) - temp_f3_3)) + temp_f3_3);
    fn_8015E904(temp_r3, temp_r3);
    goto block_18;
block_15:
    M2C_FIELD(arg0, u8 *, 0x16C) = 2U;
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_8038A8B0;
    goto block_18;
block_16:
    temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x100);
    if (temp_r3_2 & 0x1000) {
        goto block_18;
    }
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (temp_r3_2 | 0x4000);
block_18:
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        goto block_23;
    }
    M2C_FIELD(arg0, f32 *, 0x15C) = (f32) ((lbl_8038A8D8 * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x15C));
    if (!(M2C_FIELD(arg0, f32 *, 0x15C) > lbl_8038A8C8)) {
        goto block_21;
    }
    M2C_FIELD(arg0, f32 *, 0x15C) = (f32) lbl_8038A8C8;
block_21:
    fn_8015E8DC(&arg_sp20, arg0 + 0x110);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp20);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp24);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp28);
    fn_80123F20(arg0 + 0x90, arg0 + 0x110);
    if (fn_80124060((s32) arg0, arg0 + 0x80, 0x3F) == 0) {
        goto block_23;
    }
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x6000);
block_23:
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp1C = (s16) M2C_FIELD(arg0, s32 *, 0x98);
    fn_80014E84(arg0 + 0x40, (u32) &arg_sp18, 2U, arg0 + 0x80);
    var_r3 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(var_r3 & 0x4000)) {
        goto block_27;
    }
    if (!(var_r3 & 0x2000)) {
        goto block_26;
    }
    fn_8009145C(0x45U, arg0 + 0x80, 0U, 0U, lbl_8038A8B8, lbl_8038A8B0);
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x221U, arg0 + 0x80, 0U, 0U, 1U, lbl_8038A8B8);
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
block_26:
    /* add `extern f32 fn_8003CFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_27:
    return (u32) var_r3;
}
