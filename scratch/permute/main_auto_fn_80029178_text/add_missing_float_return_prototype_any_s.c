#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 fn_8015ECE4(void *p);
extern void fn_8015E8DC(void *a, void *b, f32 c);
extern void fn_800D335C(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, f32 i);
extern void fn_8009145C(s32 a, u32 b, s32 c, s32 d, f32 e, f32 f);
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern const f32 lbl_80387100;
extern const f32 lbl_80387104;
extern f32 lbl_80387108;

u32 fn_80029178(u32 arg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp30 (*(f32 *)(sp_frame + 0x20))
#define arg_sp34 (*(f32 *)(sp_frame + 0x24))
#define arg_sp38 (*(f32 *)(sp_frame + 0x28))

    f32 temp_f1;
    s32 temp_r3;
    s32 temp_r3_4;
    u16 temp_r3_5;
    u32 *var_r4;
    u8 *temp_r3_2;
    u8 *temp_r3_3;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x124);
    if (!(temp_f1 > lbl_80387100)) {
        goto block_5;
    }
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) (temp_f1 - lbl_80385B08);
    var_r4 = M2C_FIELD(arg0, u32 **, 0x100);
    if (var_r4 == NULL) {
        goto block_4;
    }
    if ((u32) *var_r4 != (u32) M2C_FIELD(arg0, u32 *, 0x104)) {
        goto block_4;
    }
    goto block_6;
block_4:
    var_r4 = NULL;
    goto block_6;
block_5:
    var_r4 = NULL;
block_6:
    if (var_r4 == NULL) {
        goto block_12;
    }
    if (!(M2C_FIELD(var_r4, u8 *, 5) & 2)) {
        goto block_12;
    }
    fn_8015E8A8(&arg_sp30, var_r4 + 0x1C, arg0 + 0x130);
    __m2c_bw1 = fn_8015ECE4(&arg_sp30);
    if (!(__m2c_bw1 >= lbl_80387104)) {
        goto block_12;
    }
    fn_8015E904(&arg_sp30, &arg_sp30);
    fn_8015E8A8(&arg_sp20, &arg_sp30, arg0 + 0x140);
    /* add `extern f32 fn_8015ECE4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    __m2c_bw2 = fn_8015ECE4(&arg_sp20);
    if (!(__m2c_bw2 < lbl_80387108)) {
        goto block_11;
    }
    M2C_FIELD(arg0, f32 *, 0x140) = arg_sp30;
    M2C_FIELD(arg0, f32 *, 0x144) = arg_sp34;
    M2C_FIELD(arg0, f32 *, 0x148) = arg_sp38;
    goto block_12;
block_11:
    fn_8015E8DC(&arg_sp20, &arg_sp20, (M2C_FIELD(arg0, f32 *, 0x120) * lbl_80385B08) / __m2c_bw2);
    temp_r3_2 = (unsigned char *) (arg0 + 0x140);
    fn_8015E874(temp_r3_2, temp_r3_2, &arg_sp20);
    temp_r3_3 = (unsigned char *) (arg0 + 0x140);
    fn_8015E904(temp_r3_3, temp_r3_3);
block_12:
    temp_r3_4 = fn_8002731C(arg0 + 0x130, 0U);
    if (temp_r3_4 == 1) {
        goto block_16;
    }
    if (temp_r3_4 >= 1) {
        goto block_17;
    }
    if (temp_r3_4 >= 0) {
        goto block_18;
    }
    goto block_17;
block_16:
    return fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_17:
    M2C_FIELD(arg0, u16 *, 0xE2) = 1U;
    M2C_FIELD(arg0, s16 *, 0xDE) = 0;
block_18:
    temp_r3_5 = M2C_FIELD(arg0, u16 *, 0xE2);
    if (temp_r3_5 == 0) {
        goto block_24;
    }
    M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) - temp_r3_5);
    if (M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        goto block_23;
    }
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x18U, arg0 + 0x80, 0U, 0U, 1U, lbl_80387104);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1A4) != 0x7B) {
        goto block_22;
    }
    fn_8009145C(0x39U, arg0 + 0x80, 0U, 0U, lbl_80387104, lbl_80387100);
block_22:
    return fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_23:
    M2C_FIELD(arg0, u16 *, 0xE2) = 0U;
block_24:
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x130);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x134);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x138);
    fn_800319F0(arg0 + 0x90, arg0 + 0x94, arg0 + 0x140);
    temp_r3 = (s32) (lbl_80385AFC * 0x600) >> 8;
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) - temp_r3);
    return (u32) temp_r3;
}
