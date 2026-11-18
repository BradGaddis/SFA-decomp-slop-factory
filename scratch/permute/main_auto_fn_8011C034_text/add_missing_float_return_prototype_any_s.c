#include "types.h"

extern f32 lbl_80385B08;
extern const f64 lbl_8038A710;
extern f32 lbl_8038A720;
extern const f32 lbl_8038A72C;
extern f32 lbl_8038A730;
extern const f32 lbl_8038A734;
extern f32 lbl_8038A738;
extern const f32 lbl_8038A73C;
extern const f32 lbl_8038A740;
extern const f32 lbl_8038A744;
extern f32 lbl_8038A748;
extern f32 lbl_8038A74C;

u32 fn_8011C034(u32 arg0, f32 farg0) {
    f32 __m2c_bw1;
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))

    f32 __attribute__((aligned(16))) temp_f31;
    f32 var_f1;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r3;
    u32 var_r30;
    u32 var_r30_2;
    u8 var_r0;
    u8 *temp_r3_3;

    if ((s8) M2C_FIELD(arg0, u8 *, 0xE2) == 0) {
        goto block_9;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
    if ((temp_r3 < 0) != 0) {
        goto block_3;
    }
    fn_800679D4((u32) temp_r3);
block_3:
    var_r30 = arg0;
    var_r29 = 0;
    goto loop_7;
block_4:
    temp_r3_2 = M2C_FIELD(var_r30, s32 *, 0x1C0);
    if ((0 > temp_r3_2) != 0) {
        goto block_6;
    }
    fn_800679D4((u32) temp_r3_2);
block_6:
    var_r30 += 4;
    var_r29 += 1;
loop_7:
    if (var_r29 < (s8) M2C_FIELD(arg0, u8 *, 0xE3)) {
        goto block_4;
    }
    goto block_17;
block_9:
    var_r3 = M2C_FIELD(arg0, s32 *, 0x34);
    if ((var_r3 < 0) != 0) {
        goto block_11;
    }
    var_r3 = fn_80067A14((u32) var_r3);
block_11:
    var_r30_2 = arg0;
    var_r29_2 = 0;
    goto loop_15;
block_12:
    var_r3 = M2C_FIELD(var_r30_2, s32 *, 0x1C0);
    if (var_r3 < 0) {
        goto block_14;
    }
    /* add `extern f32 fn_80067A14(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_80067A14((u32) var_r3);
block_14:
    var_r30_2 += 4;
    var_r29_2 += 1;
loop_15:
    if (var_r29_2 < (s8) M2C_FIELD(arg0, u8 *, 0xE3)) {
        goto block_12;
    }
    return (u32) var_r3;
block_17:
    fn_8001DA20(0U, (u32) &arg_sp10);
    fn_8015E8A8(&arg_sp10, &arg_sp10, arg0 + 0x80);
    __m2c_bw1 = (fn_8015ECE4());
    temp_f31 = (*( f32 *)(void *)&__m2c_bw1);
    fn_800315D8(arg0 + 0xC0, (u32) &arg_sp10, 0x96U, lbl_8038A72C);
    temp_r3_3 = (unsigned char *) (arg0 + 0xC0);
    fn_8015E904(temp_r3_3, temp_r3_3);
    fn_80123F20(arg0 + 0xD0, arg0 + 0xC0);
    M2C_FIELD(arg0, s32 *, 0xD4) = (s32) (M2C_FIELD(arg0, s32 *, 0xD4) + 0x8000);
    if (!(temp_f31 < M2C_FIELD(arg0, f32 *, 0xDC))) {
        goto block_19;
    }
    var_r0 = 1;
    goto block_20;
block_19:
    var_r0 = 0;
block_20:
    M2C_FIELD(arg0, u8 *, 0xE0) = var_r0;
    if ((u8) M2C_FIELD(arg0, u8 *, 0xE0) == 0) {
        goto block_23;
    }
    M2C_FIELD(arg0, s32 *, 0xE4) = (s32) ((lbl_8038A720 * (lbl_8038A730 * lbl_80385B08)) + (f32) M2C_FIELD(arg0, s32 *, 0xE4));
    if ((s32) M2C_FIELD(arg0, s32 *, 0xE4) <= 0x18E3) {
        goto block_25;
    }
    M2C_FIELD(arg0, s32 *, 0xE4) = 0x18E3;
    goto block_25;
block_23:
    M2C_FIELD(arg0, s32 *, 0xE4) = (s32) -((lbl_8038A734 * (lbl_8038A730 * lbl_80385B08)) - (f32) M2C_FIELD(arg0, s32 *, 0xE4));
    if (!(M2C_FIELD(arg0, s32 *, 0xE4) & 0x8000)) {
        goto block_25;
    }
    M2C_FIELD(arg0, s32 *, 0xE4) = 0;
block_25:
    if ((u8) M2C_FIELD(arg0, u8 *, 0xE0) == 0) {
        goto block_31;
    }
    var_f1 = lbl_8038A73C * lbl_80385B08;
    M2C_FIELD(arg0, s32 *, 0xE8) = (s32) ((lbl_8038A738 * var_f1) + (f32) M2C_FIELD(arg0, s32 *, 0xE8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0xE8) < 0x8000) {
        goto block_36;
    }
    M2C_FIELD(arg0, s32 *, 0xE8) = 0x8000;
    M2C_FIELD(arg0, s32 *, 0xEC) = (s32) ((lbl_8038A740 * (lbl_8038A744 * lbl_80385B08)) + (f32) M2C_FIELD(arg0, s32 *, 0xEC));
    if ((s32) M2C_FIELD(arg0, s32 *, 0xEC) <= 0x11C7) {
        goto block_29;
    }
    M2C_FIELD(arg0, s32 *, 0xEC) = 0x11C7;
block_29:
    var_f1 = (f32) lbl_8038A710;
    M2C_FIELD(arg0, s32 *, 0xF0) = (s32) ((lbl_8038A740 * (lbl_8038A748 * lbl_80385B08)) + (f32) M2C_FIELD(arg0, s32 *, 0xF0));
    if ((s32) M2C_FIELD(arg0, s32 *, 0xF0) <= 0x71C) {
        goto block_36;
    }
    M2C_FIELD(arg0, s32 *, 0xF0) = 0x71C;
    goto block_36;
block_31:
    var_f1 = lbl_8038A73C * lbl_80385B08;
    M2C_FIELD(arg0, s32 *, 0xE8) = (s32) -((lbl_8038A738 * var_f1) - (f32) M2C_FIELD(arg0, s32 *, 0xE8));
    if (!(M2C_FIELD(arg0, s32 *, 0xE8) & 0x8000)) {
        goto block_36;
    }
    M2C_FIELD(arg0, s32 *, 0xE8) = 0;
    M2C_FIELD(arg0, s32 *, 0xEC) = (s32) -((lbl_8038A74C * (lbl_8038A744 * lbl_80385B08)) - (f32) M2C_FIELD(arg0, s32 *, 0xEC));
    if (!(M2C_FIELD(arg0, s32 *, 0xEC) & 0x8000)) {
        goto block_34;
    }
    M2C_FIELD(arg0, s32 *, 0xEC) = 0;
block_34:
    var_f1 = (f32) lbl_8038A710;
    M2C_FIELD(arg0, s32 *, 0xF0) = (s32) -((lbl_8038A74C * (lbl_8038A748 * lbl_80385B08)) - (f32) M2C_FIELD(arg0, s32 *, 0xF0));
    if (!(M2C_FIELD(arg0, s32 *, 0xF0) & 0x8000)) {
        goto block_36;
    }
    M2C_FIELD(arg0, s32 *, 0xF0) = 0;
block_36:
    return fn_8008C92C(arg0 + 0x80, arg0 + 0x1E0, arg0 + 0x1F8, arg0 + 0x1D0, arg0, 6U, 0U, var_f1);
}
